#include "input.hpp"
#include "command.hpp"

#include <cstdarg>
#include <cstdio>
#include <cstring>
#include <string>

#include <readline/readline.h>
#include <readline/history.h>


static size_t currentEnd = 0;

static char* completeCommand(const char* text, int state)
{
	static std::vector<std::string> matches;
	static size_t index;

	if (!state)
	{
		matches.clear();
		index = 0;

		std::vector<std::string> args;
		const std::string buf(rl_line_buffer, currentEnd);
		const auto cmd = Commands::getCmd(buf, args);

		if (cmd)
		{
			const auto completions = cmd->autocomplete(args, text);
			for (const auto& completion : completions)
			{
				matches.emplace_back(completion);
			}
		}
		else
		{
			const auto len = strlen(text);

			for (const auto& cmd : Commands::commands)
			{
				if (strncmp(text, cmd.command.c_str(), len) == 0)
				{
					matches.emplace_back(cmd.command);
				}
			}
		}
	}

	if (index >= matches.size())
	{
		return nullptr;
	}
	else
	{
		return strdup(matches[index++].c_str());
	}
}

static char** completeCommand(const char* text, int start, int end)
{
	rl_attempted_completion_over = 1;
	currentEnd = end;

	return rl_completion_matches(text, completeCommand);
}

std::vector<std::string> Input::inputs;
std::mutex Input::inputsMutex;
std::thread Input::inputThread;
bool Input::running = false;

void Input::inputLoop()
{
	rl_completer_quote_characters = "\"'";
	rl_filename_quoting_desired = 1;
	rl_sort_completion_matches = 0;
	rl_attempted_completion_function = completeCommand;

	for (;;)
	{
		const auto input = readline("> ");
		add_history(input);

		std::lock_guard guard(inputsMutex);
		inputs.emplace_back(input);

		free(input);
	}
}

bool Input::init()
{
	try
	{
		inputThread = std::thread(inputLoop);
		running = true;
	}
	catch (...)
	{
		Input::print("Failed to start input thread! Aborting...\n");
		return false;
	}

	return true;
}

void Input::shutdown()
{
	if (!running)
	{
		return;
	}

	//TODO: Use sigaction to abort blocking call in inputLoop
	inputThread.detach();
}

std::vector<std::string> Input::getInputs()
{
	std::lock_guard guard(inputsMutex);

	const auto ret = inputs;
	inputs.clear();

	return ret;
}

void Input::print(const char* format, ...)
{
	rl_clear_visible_line();

	va_list args;
	va_start(args, format);
	vprintf(format, args);
	va_end(args);

	rl_on_new_line();
	rl_redisplay();
}
