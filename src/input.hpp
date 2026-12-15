#pragma once

#include <mutex>
#include <string>
#include <thread>
#include <vector>


namespace Input
{
	extern std::vector<std::string> inputs;
	extern std::mutex inputsMutex;
	extern std::thread inputThread;

	extern bool running;

	bool init();
	void inputLoop();
	void shutdown();

	std::vector<std::string> getInputs();

	__attribute__((__format__(__printf__, 1, 2)))
	void print(const char* format, ...);
};
