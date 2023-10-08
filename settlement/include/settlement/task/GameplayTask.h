#ifndef GAMEPLAY_TASK_H
#define GAMEPLAY_TASK_H

#include <memory>

#include "settlement/common.h"
#include "settlement/scene_graph/Scene.h"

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
			std::unique_ptr<SceneGraph::Scene> scene;

		public:
			GameplayTask();
			~GameplayTask() {};

			bool Initialize(ITaskConfig& config);
			void Update(Core::Time time);
			void Terminate();

			bool CreateNewScene();
			bool LoadScene(cstring sceneName);
		};
	}
}


#endif // !GAMEPLAY_TASK_H
