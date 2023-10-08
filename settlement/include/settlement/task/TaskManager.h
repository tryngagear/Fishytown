#ifndef TASK_MANAGER_H
#define TASK_MANAGER_H

#include <vector>
#include <map>
#include <memory>

#include "settlement/common.h"

#include "settlement/common.h"
#include "settlement/task/ITask.h"

namespace Settlement
{
	namespace Task
	{
		/*
		* TaskManager
		* Manager class for all tasks. It is responsible for creating, updating and deleting tasks.
		* Tasks are initialized by injecting their dependencies into the constructor.
		*/
		class TaskManager : public ITask
		{
			std::vector<TaskPtr> tasks;

		public:
			bool Initialize(ITaskConfig& config);
			void Update(Engine::Time time);
			void Terminate();

			template<typename T>
			TaskPtr GetTask()
			{
				for (const auto& task : tasks)
				{
					if (dynamic_cast<T*>(task.get()) == nullptr)
						continue;

					return task;
				}

				return nullptr;
			}

			template<typename T, typename... Deps>
			TaskPtr CreateTask(ITaskConfig& config, Deps... deps)
			{
				//pass dependencies to the constructor
				TaskPtr task = std::make_shared<T>(std::forward<Deps>(deps)...);
				if (!task->Initialize(config))
					return nullptr;

				tasks.push_back(task);
				return task;
			}

		};
	}
}

#endif // !TASK_MANAGER_H
