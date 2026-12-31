#include "task.hpp"

#include <set>


void WaitForAPICall::await_suspend(std::coroutine_handle<> h)
{
	handle = h;
	Tasks::addAPICall(*this);
}

void WaitForCallbackBase::await_suspend(std::coroutine_handle<> h)
{
	handle = h;
	Tasks::addCallback(*this);
}

namespace Tasks
{
	std::vector<WaitForAPICall*> apicalls;
	std::vector<WaitForCallbackBase*> callbacks;
	std::mutex apicallsMutex;
	std::mutex callbacksMutex;
}

void Tasks::addAPICall(WaitForAPICall& cb)
{
	std::lock_guard guard(apicallsMutex);
	apicalls.emplace_back(&cb);
}

void Tasks::addCallback(WaitForCallbackBase& cb)
{
	std::lock_guard guard(callbacksMutex);
	callbacks.emplace_back(&cb);
}

bool Tasks::finished()
{
	std::lock_guard apiguard(apicallsMutex);
	std::lock_guard cbguard(callbacksMutex);

	return apicalls.size() == 0 && callbacks.size() == 0;
}

void Tasks::onAPICallResult()
{
	//Collect resumable coroutines, unlock the mutex then resume them
	std::set<WaitForAPICall*> resume;

	apicallsMutex.lock();

	for (auto iter = apicalls.begin(); iter != apicalls.end(); )
	{
		auto apicall = *iter;
		auto& result = apicall->result;
		auto& failed = result.failed;

		if (!Steam::utils->isAPICallCompleted(result.handle, &failed))
		{
			iter++;
			continue;
		}

		if (failed)
		{
			result.failureReason = Steam::utils->getAPICallFailureReason(result.handle);
		}
		else
		{
			result.hasResult = Steam::utils->getAPIcallResult(result.handle, result.callback, result.callbackSize, result.type, &failed);
		}

		apicalls.erase(iter);
		resume.emplace(apicall);
	}

	apicallsMutex.unlock();

	for (auto& res : resume)
	{
		res->handle.resume();
	}
}

void Tasks::onCallback(const CCallback& cb)
{
	std::set<WaitForCallbackBase*> resume;

	callbacksMutex.lock();

	for (auto iter = callbacks.begin(); iter != callbacks.end(); )
	{
		auto task = *iter;

		if (task->type != cb.type || !task->check(cb.callback))
		{
			iter++;
			continue;
		}

		callbacks.erase(iter);
		task->callback = cb.callback;
		resume.emplace(task);
	}

	callbacksMutex.unlock();

	for (auto& res : resume)
	{
		res->handle.resume();
	}
}
