#include "settlement/task/GameplayTask.h"

using namespace Settlement::Task;

GameplayTask::GameplayTask()
{

}

bool GameplayTask::Initialize(ITaskConfig& config)
{
	CreateNewScene();

	return true;
}

void GameplayTask::Update(Engine::Time time)
{

}

void GameplayTask::Terminate()
{

}

bool GameplayTask::CreateNewScene()
{
	Logger::info("Empty scene created");

	return true;
}
