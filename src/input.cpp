#include "input.hpp"
#include "command.hpp"

#include <cstring>
#include <string>

#include <readline/readline.h>
#include <readline/history.h>


static char* completeCommand(const char* text, int state)
{
	static std::vector<std::string> matches;
	static int index;

	if (!state)
	{
		matches.clear();
		index = 0;

		const auto len = strlen(text);

		for (const auto& cmd : Commands::commands)
		{
			if (strncmp(text, cmd->command.c_str(), len) == 0)
			{
				matches.emplace_back(cmd->command);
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

	return rl_completion_matches(text, completeCommand);
}

std::vector<std::string> Input::inputs;
std::mutex Input::inputsMutex;
std::thread Input::inputThread;

void Input::inputLoop()
{
	rl_attempted_completion_function = completeCommand;

	for (;;)
	{
		const auto input = readline("");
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
	}
	catch (...)
	{
		printf("Failed to start input thread! Aborting...\n");
		return false;
	}

	return true;
}

void Input::shutdown()
{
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
