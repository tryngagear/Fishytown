#ifndef ITASK_H
#define ITASK_H

#include <memory>

namespace Settlement
{
	
// Typedef for a shared pointer to a task
typedef std::shared_ptr<class ITask> TaskPtr;

	/*
	* Interface for all tasks
	*/
	class ITask
	{
	public:
		virtual bool Initialize() = 0;
		virtual void Run() = 0;
		virtual void Terminate() = 0;
	};
}

#endif // !ITASK_H

