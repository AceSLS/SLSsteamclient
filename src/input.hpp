#pragma once

#include <mutex>
#include <string>
#include <vector>


namespace Input
{
	extern bool _clear;

	extern std::vector<std::string> inputs;
	extern std::mutex inputsMutex;

	extern std::vector<std::string> outputs;
	extern std::mutex outputMutex;

	bool init();
	void mainLoop(const int timeOut);

	std::vector<std::string> getInputs();

	__attribute__((__format__(__printf__, 1, 2)))
	void print(const char* format, ...);
};
