#ifndef ITASK_H
#define ITASK_H

#include <memory>

#include "settlement/engine/Timer.h"

namespace Settlement
{
	namespace Task
	{
		// Typedef for a shared pointer to a task
		typedef std::shared_ptr<class ITask> TaskPtr;


		/*
		* Interface for task configuration
		*/
		struct ITaskConfig {};

		/*
		* Interface for all tasks
		*/
		class ITask
		{
		public:
			virtual bool Initialize(ITaskConfig& config) = 0;
			virtual void Update(Engine::Time time) = 0;
			virtual void Terminate() = 0;
		};
	}
}

#endif // !ITASK_H

