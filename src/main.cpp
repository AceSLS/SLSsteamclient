#include "sdk/sdk.hpp"

#include "command.hpp"
#include "io.hpp"
#include "utils.hpp"

#include <algorithm>
#include <atomic>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <unistd.h>


int main(int nArgs, const char** ppChArgs)
{
	auto server = true;
	auto result = 1;

	std::string cmd;

	for (int i = 0; i < nArgs; i++)
	{
		const auto arg = ppChArgs[i];

		if (cmd.size() > 0)
		{
			cmd = cmd + " " + arg;
			continue;
		}

		if (strcmp(arg, "-client") == 0)
		{
			server = false;
		}
		else if (arg[0] == '+')
		{
			cmd = arg;
			cmd = cmd.substr(1, cmd.size() - 1);
		}
	}

	const char* workingDir = getenv("PWD");

	const auto oneTimeCmd = cmd.size() > 0;
	const char* username = getenv("USERNAME");
	const char* password = getenv("PASSWORD");

	sighandler_t exitHandler;

	if (!IO::init(!server && !oneTimeCmd))
	{
		printf("Failed to initialize I/O!\n");
		goto iofailure;
	}

	IO::print("Starting in %s\n", workingDir);

	if (server && !username)
	{
		IO::print("No username specified! Please set the USERNAME environment variable\n");
		goto steamfailure;
	}

	IO::print("LD_LIBRARY_PATH: %s\n", getenv("LD_LIBRARY_PATH"));
	
	if (!Steam::init(server))
	{
		IO::print("Failed to initialize steam!\n");
		goto steamfailure;
	}

	if (!Steam::login(username, password))
	{
		IO::print("Login failed!\n");
		goto failure;
	}

	Commands::init();

	static std::atomic_bool exit = false;
	static_assert(std::atomic_bool::is_always_lock_free, "main::exit must be always lock free");

	exitHandler = std::signal(SIGTERM, [](const int sig)
	{
		Steam::exit = 1;
	});

	if (exitHandler == SIG_ERR)
	{
		IO::print("Failed to create exit signal handler!\n");
		goto failure;
	}

	while (Steam::exit == 0 || !Tasks::finished())
	{
		usleep(1000 * 100);

		Steam::processCallbacks();

		if (Steam::serverMode)
		{
			continue;
		}

		std::vector<std::string> inputs;

		if (oneTimeCmd)
		{
			static bool ran = false;
			if (!ran)
			{
				inputs = { cmd, "exit" };
				ran = true;
			}
		}
		else
		{
			inputs = IO::getInputs();
		}

		for (const auto& input : inputs)
		{
			std::vector<std::string> args, grep;
			const auto cmd = Commands::getCmd(input, args, &grep);

			if (!cmd)
			{
				IO::print("Unknown command!\n");
				continue;
			}

			std::transform(grep.begin(), grep.end(), grep.begin(), [](const auto& filter)
			{
				return Utils::tolower(filter);
			});

			auto lines = Utils::strsplit(cmd->execute(args), "\n");
			lines.erase(std::remove_if(lines.begin(), lines.end(), [&grep](const auto& line)
			 {
				const auto lowerline = Utils::tolower(line);

				for (const auto& filter : grep)
				{
					if (!strstr(lowerline.c_str(), filter.c_str()))
					{
						return true;
					}
				}

				return false;
			 }), lines.end());

			for (const auto& line : lines)
			{
				if (line.size() < 1)
				{
					continue;
				}

				IO::print("%s\n", line.c_str());
			}
		}
	}

	result = 0;

	IO::print("Shutting down. Bye\n");

failure:
	Steam::shutdown(Steam::exit == 2);

steamfailure:
	IO::shutdown();

iofailure:
	return result;
}
