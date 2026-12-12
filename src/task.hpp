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
	bool __waitingForAPICallResult = false;

public:
	//Task done
	constexpr virtual bool completed() { return __failed || __completed; }
	//Task failed
	constexpr virtual bool failed() { return __failed; }
	//Task ran, but didn't finish yet
	constexpr virtual bool ran() { return __ran; }
	constexpr virtual bool waitingForAPICall() { return __waitingForAPICallResult; }
	constexpr virtual bool waitingForCallback() { return __waitingForCallback; }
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

	constexpr virtual bool onAPICallResult()
	{
		if (!__waitingForAPICallResult)
		{
			return false;
		}

		__waitingForAPICallResult = false;
		return true;
	};

	constexpr virtual bool onCallback(const CCallback& cb)
	{
		if (!__waitingForCallback)
		{
			return false;
		}

		__waitingForCallback = false;
		return false;
	}
};

class CTaskList : public CTask
{
public:
	std::vector<std::shared_ptr<CTask>> tasks;

	bool waitingForAPICall() override;
	bool waitingForCallback() override;

	bool run() override;
	bool onAPICallResult() override;
	bool onCallback(const CCallback& cb) override;

	void updateStates();
};

namespace Tasks
{
	extern std::vector<std::shared_ptr<CTask>> tasks;
	extern std::mutex tasksMutex;

	void addTask(const std::shared_ptr<CTask>& task);
	void runTasks();
	void onCallback(const CCallback& cb);
	void onAPICallResult();
}
