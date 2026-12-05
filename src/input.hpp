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

	bool init();
	void inputLoop();
	void shutdown();

	std::vector<std::string> getInputs();
};
