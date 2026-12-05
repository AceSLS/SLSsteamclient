#include "input.hpp"

#include <cstdio>
#include <sstream>
#include <string>
#include <unistd.h>


std::vector<std::string> Input::inputs;
std::mutex Input::inputsMutex;
std::thread Input::inputThread;

void Input::inputLoop()
{
	std::ostringstream input;

	for (;;)
	{
		const auto chr = static_cast<char>(getchar());

		if (chr == '\n')
		{
			std::lock_guard guard(inputsMutex);
			inputs.emplace_back(input.str());

			input.str("");
			input.clear();
		}
		else if (isprint(chr))
		{
			input << chr;
		}

		//usleep(1000 * 1);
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
