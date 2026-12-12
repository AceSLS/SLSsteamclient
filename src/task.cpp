#include "task.hpp"
#include "input.hpp"
#include <algorithm>


bool CTaskList::waitingForAPICall()
{
	for (const auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		return task->waitingForAPICall();
	}

	return false;
}

bool CTaskList::waitingForCallback()
{
	//Do not continue when child failed
	for (const auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		return task->waitingForCallback();
	}

	return false;
}

bool CTaskList::run()
{
	for(auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		if (task->ran())
		{
			return false;
		}

		const auto ran = task->run();
		updateStates();
		return ran;
	}

	__completed = true;
	return true;
}

bool CTaskList::onAPICallResult()
{
	for (const auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		if (!task->waitingForAPICall())
		{
			return false;
		}

		const auto ran = task->onAPICallResult();
		updateStates();
		return ran;
	}

	return false;
}

bool CTaskList::onCallback(const CCallback& cb)
{
	for (const auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		if (!task->waitingForCallback())
		{
			return false;
		}

		const auto ran = task->onCallback(cb);
		updateStates();
		return ran;
	}

	return false;
}

void CTaskList::updateStates()
{
	for (const auto& task : tasks)
	{
		__failed |= task->failed();
	}
}

std::vector<std::shared_ptr<CTask>> Tasks::tasks;
std::mutex Tasks::tasksMutex;

void Tasks::addTask(const std::shared_ptr<CTask>& task)
{
	const auto guard = std::lock_guard(tasksMutex);
	tasks.emplace_back(task);
}

void Tasks::runTasks()
{
	const auto guard = std::lock_guard(tasksMutex);

	tasks.erase(std::remove_if(tasks.begin(), tasks.end(), [](const auto& task)
	{
		return task->completed() || task->failed();

	}), tasks.end());

	for (const auto& task : tasks)
	{
		if (!task->ran())
		{
			task->run();
		}
	}
}

void Tasks::onAPICallResult()
{
	const auto guard = std::lock_guard(tasksMutex);

	for (const auto& task : tasks)
	{
		if (task->waitingForAPICall())
		{
			task->onAPICallResult();
		}
	}
}

void Tasks::onCallback(const CCallback& cb)
{
	const auto guard = std::lock_guard(tasksMutex);

	for (const auto& task : tasks)
	{
		if (task->waitingForCallback())
		{
			task->onCallback(cb);
		}
	}
}
