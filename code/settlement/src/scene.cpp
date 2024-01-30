#include "scene.h"

using namespace settlement;

Scene::Scene()
{
	this->priority = 0;
}

Scene::~Scene()
{

}

void Scene::SceneSetPriority(int priority)
{
	this->priority = priority;
}

void Scene::TestSceneInit()
{
	sceneWorld.import<modules::RenderModule>();

	MaterialData materialData = {
		"testMaterial",
		"assets/textures/texture.png",
		"assets/shaders/textureShader.vert",
		"assets/shaders/textureShader.frag"
	};

	auto material = CreateMaterialEntity(sceneWorld, materialData);

	auto entity = sceneWorld.entity("TestEntity")
		.set<components::Position>({ {0.0f, 0.0f, 1.0f} })
		.add<components::Rotation>()
		.add<components::Renderable>();
	auto drawObject = CreateDrawObjectEntity(sceneWorld, material, entity);
	drawObject.add<components::Mesh>();
	components::Mesh& mesh = *drawObject.get_mut<components::Mesh>();
	
	//mesh.vertices.assign(geometry::cube_indicies, geometry::cube_indicies + 288);
	//mesh.indices.assign(geometry::cube_vertices, geometry::cube_vertices + 36);
}

void Scene::SceneLoad() {

}

void Scene::SceneUpdate() {

}