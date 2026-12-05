#include "task.hpp"
#include <algorithm>


bool CTaskList::run()
{
	//Do not continue when child failed
	if (__failed)
	{
		return false;
	}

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

		const bool ran = task->run();
		if (ran)
		{
			__failed |= task->failed();
		}

		return ran;
	}

	__completed = true;
	return true;
}

bool CTaskList::onCallback(const CCallback& cb)
{
	for (const auto& task : tasks)
	{
		if (task->completed())
		{
			continue;
		}

		return task->onCallback(cb);
	}

	return false;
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

	for (auto& task : tasks)
	{
		if (!task->ran())
		{
			task->run();
		}
	}
}

void Tasks::onCallback(const CCallback& cb)
{
	const auto guard = std::lock_guard(tasksMutex);

	for (auto& task : tasks)
	{
		task->onCallback(cb);
	}
}
