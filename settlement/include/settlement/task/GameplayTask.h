#ifndef GAMEPLAY_TASK_H
#define GAMEPLAY_TASK_H

#include <memory>

#include "settlement/common.h"
#include "settlement/engine/Scene.h"

#include "ITask.h"

namespace Settlement
{
	namespace Task
	{
		class GameplayTaskConfig : public ITaskConfig
		{

		};

		class GameplayTask : public ITask
		{
			std::unique_ptr<Engine::Scene> scene;

		public:
			GameplayTask();
			~GameplayTask() {};

			bool Initialize(ITaskConfig& config);
			void Update(Engine::Time time);
			void Terminate();

			bool CreateNewScene();
			bool LoadScene(cstring sceneName);
		};
	}
}


#endif // !GAMEPLAY_TASK_H
