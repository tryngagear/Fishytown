#ifndef SETTLEMENT_SCENE_H
#define SETTLEMENT_SCENE_H

#include <flecs.h>

#include "modules/render_module.h"
#include "ecs/render.h"

#include "rendering/Vulkan/settlement_vk.h"

namespace settlement {
	/*
	* A scene is a collection of entities that are all part of the same scene.
	*/
	class Scene 
	{
		int priority;
		flecs::world sceneWorld;
		flecs::table materialTable;
		flecs::table meshTable;
		flecs::table transformTable;
		flecs::table cameraTable;
		flecs::table canvasTable;

	protected:

	public:
		Scene();
		~Scene();
		void SceneLoad();
		void SceneSetPriority(int priority);
		void TestSceneInit();
		void SceneUpdate();
	};
}

#endif // !SETTLEMENT_SCENE_H
