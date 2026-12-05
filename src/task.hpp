#pragma once

#include "sdk/sdk.hpp"
#include <memory>
#include <mutex>
#include <vector>


class CTask
{
protected:
	bool __completed = false;
	bool __failed = false;
	bool __ran = false;
	bool __waitingForCallback = false;

public:
	//Task done
	constexpr virtual bool completed() { return __failed || __completed; }
	//Task failed
	constexpr virtual bool failed() { return __failed; }
	//Task ran, but didn't finish yet
	constexpr virtual bool ran() { return __ran; }
	//Try running task
	constexpr virtual bool run()
	{
		if (__ran)
		{
			return false;
		}

		__ran = true;
		return true;
	}

	constexpr virtual bool onCallback(const CCallback& cb) { return false; }
};

class CTaskList : public CTask
{
public:
	std::vector<std::shared_ptr<CTask>> tasks;

	bool run() override;
	bool onCallback(const CCallback& cb) override;
};

namespace Tasks
{
	extern std::vector<std::shared_ptr<CTask>> tasks;
	extern std::mutex tasksMutex;

	void addTask(const std::shared_ptr<CTask>& task);
	void runTasks();
	void onCallback(const CCallback& cb);
}
