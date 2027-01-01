#include "io.hpp"
#include "command.hpp"
#include "utils.hpp"

#include <csignal>
#include <cstdarg>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <poll.h>
#include <string>
#include <sys/wait.h>
#include <unistd.h>

#include <readline/readline.h>
#include <readline/history.h>


static bool fzf(const std::string& input, const std::vector<std::string>& options, std::string& choice)
{
	int pipeIn[2];
	int pipeOut[2];

	if (pipe(pipeIn) == -1)
	{
		return false;
	}

	if (pipe(pipeOut) == -1)
	{
		close(pipeIn[0]);
		close(pipeIn[1]);

		return false;
	}

	const auto pid = fork();
	if (pid == 0)
	{
		//Close write end
		close(pipeIn[1]);
		//Close read end
		close(pipeOut[0]);

		dup2(pipeIn[0], STDIN_FILENO);
		dup2(pipeOut[1], STDOUT_FILENO);

		execlp("fzf", "fzf", "--select-1", "--exit-0", "--query", input.c_str(), nullptr);
		exit(1);
	}

	//Close read end
	close(pipeIn[0]);
	//Close write end
	close(pipeOut[1]);

	for (const auto& option : options)
	{
		write(pipeIn[1], option.c_str(), option.size());
		write(pipeIn[1], "\n", 1);
	}

	close(pipeIn[1]);

	std::ostringstream ss;
	size_t numRead;
	char buf[8192];

	while ((numRead = read(pipeOut[0], buf, sizeof(buf))) > 0)
	{
		ss << std::string(buf, numRead);
	}

	close(pipeOut[0]);

	int status;
	waitpid(pid, &status, 0);

	if (!WIFEXITED(status))
	{
		return false;
	}

	choice = ss.str();
	choice = choice.substr(0, choice.size() - 1); //Cut off newline

	return true;
}

static char** completeCommand(const char* text, int start, int end)
{
	rl_attempted_completion_over = 1;

	std::vector<std::string> args;
	const std::string buf(rl_line_buffer, end);
	const auto cmd = Commands::getCmd(buf, args, nullptr, true, true);

	std::vector<std::string> options;

	if (cmd && args.size() > 0) //Only run cmd autocomplete when args begun
	{
		const auto completions = cmd->autocomplete(args);

		//Reparse command, leaving quotes untouched for adding them to fzf if required
		std::vector<std::string> argsUnstripped;
		Commands::getCmd(buf, argsUnstripped, nullptr, false, true);
		const auto unstripped = argsUnstripped[argsUnstripped.size() - 1];
		const auto addQuotes = unstripped.starts_with("\"");

		for (const auto& completion : completions)
		{
			if (addQuotes)
			{
				options.emplace_back("\"" + completion + "\"");
			}
			else
			{
				options.emplace_back(completion);
			}
		}
	}
	else
	{
		for (const auto& cmd : Commands::commands)
		{
			options.emplace_back(cmd->getName());
		}
	}

	std::string choice;
	if (!fzf(text, options, choice) || choice.empty())
	{
		return nullptr;
	}

	if (choice.find(" ") != std::string::npos)
	{
		if (!choice.starts_with("\""))
		{
			choice.insert(choice.begin(), '\"');
		}
		if (!choice.ends_with("\""))
		{
			choice.insert(choice.end(), '\"');
		}
	}

	char** out = reinterpret_cast<char**>(malloc(sizeof(char*) * 2));
	out[0] = strdup(choice.c_str());
	out[1] = nullptr;

	return out;
}

static int history(int, int)
{
	const auto list = history_list();
	if (!list)
	{
		return 0;
	}

	std::vector<std::string> hist;

	auto i = 0u;
	HIST_ENTRY* entry;

	while ((entry = list[i++]))
	{
		if (entry->line)
		{
			hist.emplace_back(entry->line);
		}
	}

	std::string choice;
	if (fzf(rl_line_buffer, hist, choice))
	{
		rl_replace_line(choice.c_str(), 0);
		rl_point = rl_end;
		rl_redisplay();
	}

	return 0;
}

static void inputLine(char* line)
{
	if (!line)
	{
		return;
	}

	add_history(line);

	std::lock_guard guard(IO::inputsMutex);
	IO::inputs.emplace_back(line);

	free(line);
}

namespace IO
{
	std::atomic_bool clear;
	std::atomic_bool exit;
	std::atomic_bool winch;

	std::vector<std::string> inputs;
	std::mutex inputsMutex;

	std::vector<std::string> outputs;
	std::mutex outputMutex;

	std::thread thread;
	bool input;
}

void IO::mainLoop()
{
	for (;;)
	{
		if (rl_instream)
		{
			if (clear)
			{
				clear = false;
				printf("\n");
				rl_on_new_line();
				rl_replace_line("", 0);
				rl_redisplay();
			}
			if (winch)
			{
				winch = false;
				rl_resize_terminal();
			}

			pollfd fd { };
			fd.fd = fileno(rl_instream);
			fd.events = POLLIN;

			if (poll(&fd, 1, TIMEOUT) > 0 && fd.revents & POLLIN)
			{
				rl_callback_read_char();
			}
		}
		else
		{
			usleep(1000 * TIMEOUT);
		}

		rl_clear_visible_line();

		std::lock_guard guard(outputMutex);
		for (const auto& outputs : outputs)
		{
			printf("%s", outputs.c_str());
		}

		outputs.clear();

		rl_on_new_line();
		rl_redisplay();

		if (exit)
		{
			break;
		}
	}
}

bool IO::init(const bool enableInput)
{
	if (enableInput)
	{
		const auto path = getenv("PATH");

		if (!path)
		{
			printf("Failed to get PATH for IO::init fzf checking!\n");
			return false;
		}

		const auto dirs = Utils::strsplit(path, ":");
		auto fzf = false;

		for (const auto& dir : dirs)
		{
			std::filesystem::path path(dir);
			path.append("fzf");

			if (std::filesystem::exists(path))
			{
				fzf = true;
				break;
			}
		}

		if (!fzf)
		{
			printf("fzf not in PATH! Please install fzf\n");
			return false;
		}

		const auto sigIntHandler = std::signal(SIGINT, [](const int signal)
		{
			clear = true;
		});
		const auto sigWinchHandler = std::signal(SIGWINCH, [](const int signal)
		{
			winch = true;
		});

		if (sigIntHandler == SIG_ERR || sigWinchHandler == SIG_ERR)
		{
			printf("Failed to setup IO signal handlers!\n");
		}
		
		rl_completer_quote_characters = "\"'";
		rl_filename_quoting_desired = 1;
		rl_sort_completion_matches = 0;
		rl_attempted_completion_function = completeCommand;

		rl_bind_keyseq("\\C-r", history);

		rl_callback_handler_install("> ", inputLine);
	}

	try
	{
		thread = std::thread(mainLoop);
	}
	catch (...)
	{
		return false;
	}

	return true;
}

std::vector<std::string> IO::getInputs()
{
	std::lock_guard guard(inputsMutex);

	const auto ret = inputs;
	inputs.clear();

	return ret;
}

void IO::print(const char* format, ...)
{
	va_list args, copy;
	va_start(args, format);
	va_copy(copy, args);

	const auto size = vsnprintf(nullptr, 0, format, args) + 1;
	std::string formatted;
	formatted.resize(size);
	vsnprintf(formatted.data(), formatted.size(), format, copy);
	formatted.resize(formatted.size() - 1); //Cut off \0

	va_end(args);
	va_end(copy);

	static const auto logfile = getenv("LOGFILE");
	if (logfile)
	{
		static std::ofstream fs(logfile);
		if (fs.is_open())
		{
			fs << formatted;
			fs.flush();
		}
	}

	std::lock_guard guard(outputMutex);
	outputs.emplace_back(std::move(formatted));
}

void IO::shutdown()
{
	exit = true;
	thread.join();
}
