#include "sdk/sdk.hpp"

#include "command.hpp"
#include "input.hpp"
#include "task.hpp"

#include <atomic>
#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dlfcn.h>
#include <unistd.h>


int main(int nArgs, const char** ppChArgs)
{
	bool server = true;

	printf("nArgs %u\n", nArgs);

	for (int i = 0; i < nArgs; i++)
	{
		printf("Arg %u -> %s\n", i, ppChArgs[i]);
	}

	if (nArgs > 1 && strcmp(ppChArgs[1], "-client") == 0)
	{
		server = false;
	}

	const char* workingDir = getenv("PWD");
	printf("Starting in %s\n", workingDir);

	printf("LD_LIBRARY_PATH: %s\n", getenv("LD_LIBRARY_PATH"));
	
	if (!Steam::init(server))
	{
		printf("Failed to initialize steam!\n");
		return 1;
	}

	Steam::login(username, id);

	if (!Steam::serverMode && !Input::init())
	{
		printf("Failed to initialize input!\n");
		return 1;
	}

	static std::atomic_bool exit = false;

	std::signal(SIGINT, [](int sig)
	{
		exit = true;
		printf("SIGINT received! Shutting down...\n");
	});

	while (!exit)
	{
		usleep(1000 * 100);

		Tasks::runTasks();
		Steam::mainLoop();

		if (Steam::serverMode)
		{
			continue;
		}

		const auto inputs = Input::getInputs();

		for (const auto& input : inputs)
		{
			printf("Processing %s\n", input.c_str());

			std::vector<std::string> args;
			auto cmd = Commands::getCmd(input, args);

			if (!cmd)
			{
				printf("Unknown command!\n");
				continue;
			}

			cmd->run(args);
		}
	}

	Input::shutdown();
	Steam::shutdown();

	printf("Bye\n");

	return 0;
}
