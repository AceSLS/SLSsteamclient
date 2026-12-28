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
	Input::print("Starting in %s\n", workingDir);

	const auto oneTimeCmd = cmd.size() > 0;
	const char* username = getenv("USERNAME");
	const char* password = getenv("PASSWORD");

	if (server && !username)
	{
		Input::print("No username specified! Please set the USERNAME environment variable\n");
		goto done;
	}


	Input::print("LD_LIBRARY_PATH: %s\n", getenv("LD_LIBRARY_PATH"));
	
	if (!Steam::init(server))
	{
		Input::print("Failed to initialize steam!\n");
		goto done;
	}

	if (!Steam::login(username, password))
	{
		Input::print("Login failed!\n");
		goto shutdown;
	}

	if (!Steam::serverMode)
	{
		if (!oneTimeCmd && !Input::init())
		{
			Input::print("Failed to initialize input!\n");
			goto shutdown;
		}

		Commands::init();
	}

	static std::atomic_bool exit = false;
	static_assert(std::atomic_bool::is_always_lock_free, "main::exit must be always lock free");

	std::signal(SIGTERM, [](const int sig)
	{
		exit = true;
	});

	while (!Steam::exit && !exit)
	{
		//Server does not wait in Input::mainLoop, so we add artificial delay
		if (server)
		{
			usleep(1000 * 100);
		}

		Input::mainLoop(100); //Wait 100ms for potential input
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
			std::vector<std::string> args, grep;
			const auto cmd = Commands::getCmd(input, args, &grep);

			if (!cmd)
			{
				Input::print("Unknown command!\n");
				continue;
			}

			std::transform(grep.begin(), grep.end(), grep.begin(), [](const auto& filter)
			{
				return Utils::tolower(filter);
			});

			auto lines = Utils::strsplit(cmd->run(args), "\n");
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

				Input::print("%s\n", line.c_str());
			}
		}
	}

	result = 0;

shutdown:
	Input::print("Shutting down\n");
	Steam::shutdown();

done:
	//Print pending messages
	Input::mainLoop(0);

	return result;
}
