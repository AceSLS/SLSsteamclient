#pragma once

#include <atomic>
#include <mutex>
#include <string>
#include <vector>


namespace Input
{
	extern std::atomic_bool _clear;
	static_assert(std::atomic_bool::is_always_lock_free, "Input::_clear must be always lock free");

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
