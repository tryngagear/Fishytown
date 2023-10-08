#include "settlement/task/TaskManager.h"

using namespace Settlement::Task;

bool TaskManager::Initialize(ITaskConfig& config)
{
	return true;
}

void TaskManager::Update(Engine::Time time)
{
	for(auto& task : tasks)
		task->Update(time);
}

void TaskManager::Terminate()
{
	for(auto& task : tasks)
		task->Terminate();
}
