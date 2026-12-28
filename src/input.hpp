#pragma once

#include <atomic>
#include <mutex>
#include <string>
#include <thread>
#include <vector>


namespace Input
{
	constexpr int TIMEOUT = 100;

	extern std::atomic_bool clear;
	extern std::atomic_bool exit;
	static_assert(std::atomic_bool::is_always_lock_free, "Input::clear must be always lock free");
	static_assert(std::atomic_bool::is_always_lock_free, "Input::exit must be always lock free");

	extern std::vector<std::string> inputs;
	extern std::mutex inputsMutex;

	extern std::vector<std::string> outputs;
	extern std::mutex outputMutex;

	extern std::thread thread;
	extern bool input;

	bool init(const bool enableInput);
	void mainLoop();
	std::vector<std::string> getInputs();
	__attribute__((__format__(__printf__, 1, 2)))
	void print(const char* format, ...);
	void shutdown();
};
