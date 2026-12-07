#include "sdk/sdk.hpp"

#include "command.hpp"
#include "input.hpp"
#include "task.hpp"
#include "utils.hpp"

#include <algorithm>
#include <atomic>
#include <cctype>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <unistd.h>


int main(int nArgs, const char** ppChArgs)
{
	bool server = true;

	Input::print("nArgs %u\n", nArgs);

	for (int i = 0; i < nArgs; i++)
	{
		Input::print("Arg %u -> %s\n", i, ppChArgs[i]);
	}

	if (nArgs > 1 && strcmp(ppChArgs[1], "-client") == 0)
	{
		server = false;
	}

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

	Steam::login(username, password);

	if (!Steam::serverMode)
	{
		if (!Input::init())
		{
			Input::print("Failed to initialize input!\n");
			return 1;
		}

		Commands::init();
	}

	static std::atomic_bool exit = false;

	std::signal(SIGINT, [](int sig)
	{
		exit = true;
		Input::print("SIGINT received! Shutting down...\n");
	});

	while (!exit)
	{
		usleep(1000 * 100);

		Tasks::runTasks();
		Steam::processCallbacks();

		if (Steam::serverMode)
		{
			continue;
		}

		const auto inputs = Input::getInputs();

		for (const auto& input : inputs)
		{
			Input::print("Processing %s\n", input.c_str());

			const auto split = Utils::strsplit(input, "~");

			std::vector<std::string> args;
			auto cmd = Commands::getCmd(split.at(0), args);

			if (!cmd)
			{
				Input::print("Unknown command!\n");
				continue;
			}

			auto filter = std::string();
			if (split.size() > 1)
			{
				filter = split.at(1);
				std::transform(filter.begin(), filter.end(), filter.begin(), [](const auto& ch)
				{
					return tolower(ch);
				});
			}

			const auto lines = Utils::strsplit(cmd->run(args), "\n");
			for (const auto& line : lines)
			{
				if (line.size() < 1)
				{
					continue;
				}

				if (filter.size() > 0)
				{
					auto lowerLine = line;
					std::transform(lowerLine.begin(), lowerLine.end(), lowerLine.begin(), [](const auto& ch)
					{
						return tolower(ch);
					});

					if (!strstr(lowerLine.c_str(), filter.c_str()))
					{
						continue;
					}
				}

				Input::print("%s\n", line.c_str());
			}
		}
	}

	Input::shutdown();
	Steam::shutdown();

	Input::print("Bye\n");

	return 0;
}
