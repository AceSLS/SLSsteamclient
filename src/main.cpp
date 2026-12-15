#include "sdk/sdk.hpp"

#include "command.hpp"
#include "input.hpp"
#include "task.hpp"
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

	const auto oneTimeCmd = cmd.size() > 0;
	const char* username = getenv("USERNAME");
	const char* password = getenv("PASSWORD");

	if (server && !username)
	{
		Input::print("No username specified! Please set the USERNAME environment variable\n");
		return 1;
	}

	const char* workingDir = getenv("PWD");
	Input::print("Starting in %s\n", workingDir);

	Input::print("LD_LIBRARY_PATH: %s\n", getenv("LD_LIBRARY_PATH"));
	
	if (!Steam::init(server))
	{
		Input::print("Failed to initialize steam!\n");
		return 1;
	}

	if (!Steam::login(username, password))
	{
		Input::print("Login failed!\n");
		return 1;
	}

	if (!Steam::serverMode)
	{
		if (!oneTimeCmd && !Input::init())
		{
			Input::print("Failed to initialize input!\n");
			return 1;
		}

		Commands::init();
	}

	static std::atomic_bool exit = false;

	std::signal(SIGTERM, [](int sig)
	{
		exit = true;
		Input::print("SIGTERM received! Shutting down...\n");
	});

	std::signal(SIGINT, [](int sig)
	{
		exit = true;
		Input::print("SIGINT received! Shutting down...!\n");
	});

	while (!Steam::exit && !exit)
	{
		usleep(1000 * 100);

		Tasks::runTasks();
		Steam::processCallbacks();

		if (Steam::serverMode)
		{
			continue;
		}

		std::vector<std::string> inputs;

		if (oneTimeCmd)
		{
			inputs = { cmd, "exit" };
		}
		else
		{
			inputs = Input::getInputs();
		}

		for (const auto& input : inputs)
		{
			auto split = Utils::strsplit(input, "~");

			std::vector<std::string> args;
			const auto cmd = Commands::getCmd(split.at(0), args);
			split.erase(split.begin());

			if (!cmd)
			{
				Input::print("Unknown command!\n");
				continue;
			}

			std::transform(split.begin(), split.end(), split.begin(), [](const auto& filter)
			{
				return Utils::tolower(filter);
			});

			auto lines = Utils::strsplit(cmd->run(args), "\n");
			lines.erase(std::remove_if(lines.begin(), lines.end(), [&split](const auto& line)
			 {
				const auto lowerline = Utils::tolower(line);

				for (const auto& filter : split)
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

				Input::print("%s\n", line.c_str());
			}
		}
	}

	Steam::shutdown();
	Input::shutdown();

	return 0;
}
