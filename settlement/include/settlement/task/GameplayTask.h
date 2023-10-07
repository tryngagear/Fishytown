#ifndef GAMEPLAY_TASK_H
#define GAMEPLAY_TASK_H


#include "settlement/common.h"
#include "ITask.h"

namespace Settlement
{
	namespace Task
	{
		class GameplayTask : public ITask
		{
		public:
			GameplayTask();
			~GameplayTask() {};

			bool Initialize(ITaskConfig& config);
			void Update(Core::Time time);
			void Terminate();
		};
	}
}


#endif // !GAMEPLAY_TASK_H
