#include "components/rendering/rendering_component.h"
#include "systems/rendering/rendering_system.h"
#include "modules/rendering_module.h"

using namespace settlement;


void components::RegisterRenderingComponents(flecs::world& world)
{
	world.component<components::WindowRef>()
		.add(flecs::Exclusive);
	world.component<components::Renderer>();
	world.component<components::Renderable>();
	world.component<components::DrawObject>();
}

flecs::entity components::CreateRenderEntity(flecs::world& world, cstring entityName, flecs::entity& windowEntity)
{
	// Create the renderer entity	
	flecs::entity rendererEntity = world.entity(entityName)
		.add<components::Renderer>();
	
	flecs::entity cameraEntity = components::CreateCameraEntity(world, settlement::math::Vec3f{0.0f, 0.0f, -1.0f});
	rendererEntity.add<components::WindowRef>(windowEntity);
	rendererEntity.add<components::MainCamera>(cameraEntity);

	return rendererEntity;
}
flecs::entity components::CreateDrawObjectEntity(flecs::world& world, cstring entityName, flecs::entity& material, flecs::entity& parent)
{
	flecs::entity drawObjectEntity = world.entity(entityName)
		.add<components::DrawObject>()
		.add<components::MaterialRef>(material)
		.set<components::Mesh>({CreateCube()}) //temp
		.add(EcsChildOf, parent);

	return drawObjectEntity;
}

void systems::RendererOnAddSystem(flecs::entity e, const components::Renderer& renderer)
{

	glewExperimental = GL_TRUE;
	GLenum glewError = glewInit();
	
	glEnable(GL_CULL_FACE);
	glFrontFace(GL_CW);
	glCullFace(GL_BACK);
	
	if (glewError != GLEW_OK)
	{
		printf("Error initializing GLEW! %s\n", glewGetErrorString(glewError));
	}

	if (SDL_GL_SetSwapInterval(1) < 0)
	{
		auto error = SDL_GetError();
		//TODO: Log error
		//return false;
	}
	glMatrixMode(GL_PROJECTION); //TODO: Render Config
	glLoadIdentity();
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		//return false;
	}
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();

	if (glGetError() != GL_NO_ERROR)
	{
		//TODO:: Log error
		//return false;
	}

	//Initialize clear color
	glClearColor(0.f, 0.f, 0.f, 1.f);
	if (glGetError() != GL_NO_ERROR)
	{
		//TODO: Log error
		//return false;
	}
}

void systems::RenderingSystem(flecs::entity& e, components::Renderer& renderer) {
	auto window = e.target<components::WindowRef>().get<components::WindowSettings>();
	auto camera = e.target<components::MainCamera>().get<components::Camera>();
	auto camPos = e.target<components::MainCamera>().get<components::Position>();
	//glm_perspective(45.0f, 800.0f/600.0f, 1.0f, 10.0f, renderer.ProjMat);
	//components::CameraGetViewMatrix(*camPos, *camera, renderer.ViewMat);
}

void systems::DrawObject(flecs::iter& it)
{
	auto r = it.world().entity("Renderer");
	auto cam = r.target<components::MainCamera>();
	auto i = it.entity(0);
	auto rot = i.get<components::Rotation>()->rotation;
	auto pos = i.get<components::Position>()->position;
	glClearColor(0.1f, 1.0f, 0.1f, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	
	i.children([&](flecs::entity child) {
		if (child.has<components::DrawObject>()) {
		

			auto mesh = child.get<components::Mesh>();
			auto shader = child.target<components::MaterialRef>().get<components::Material>()->shader_handle;
			auto t = child.target<components::MaterialRef>().get<components::Material>()->texture;

			glActiveTexture(GL_TEXTURE0);
			glBindTexture(GL_TEXTURE_2D, t);

			glUseProgram(shader);
			
			mat4 ModelMat = GLM_MAT4_IDENTITY_INIT;
			vec3 boot = { rot.x, rot.y, rot.z };
			mat4 ProjMat;
			mat4 ViewMat;
			mat4 mvp;
			glm_rotate_x(ModelMat, rot.x, ModelMat);
			glm_rotate_y(ModelMat, rot.y, ModelMat);
			glm_translate(ModelMat, vec3{ pos.x, pos.y, pos.z });
			glm_perspective(math::toRadians(45.0f), 800.0f/600.0f, -1.0f, 20.0f, ProjMat);
			components::CameraGetViewMatrix(*cam.get<components::Position>(), *cam.get<components::Camera>(), ViewMat);

			glUniformMatrix4fv(glGetUniformLocation(shader, "model"), 1, GL_FALSE, ModelMat[0]);
			glUniformMatrix4fv(glGetUniformLocation(shader, "view"), 1, GL_FALSE, ViewMat[0]);
			glUniformMatrix4fv(glGetUniformLocation(shader, "projection"), 1, GL_FALSE, ProjMat[0]);

			glBindVertexArray(mesh->vao);
			glDrawElements(GL_TRIANGLES, mesh->indices.size(), GL_UNSIGNED_INT, 0);
			//glDrawArrays(GL_TRIANGLES, 0, 36);
			glBindVertexArray(0);
		}
	});
}

void systems::RegisterRenderingSystems(flecs::world& world)
{
	world.system<components::Renderer>()
		.kind<TransformPhase>()
		.each(systems::RenderingSystem);
	world.system<components::Renderable>() //TODO: sort by material, defer and batch render, other genral optimizations
		.kind<RenderPhase>()
		.iter(systems::DrawObject);
}

void systems::RegisterRenderingEvents(flecs::world& world)
{
	world.observer<components::Renderer>()
		.event(flecs::OnAdd)
		.each(systems::RendererOnAddSystem);
}

/*
void systems::AddMaterial(flecs::world& world, cstring entityName, components::MaterialData& data)
{
	flecs::entity renderer = world.lookup("Renderer");
	components::CreateMaterialEntity(world, entityName, data).child_of(renderer);
}
*/
modules::RenderingModule::RenderingModule(flecs::world& world)
{
	world.import<modules::PhasesModule>();
	world.import<modules::CameraModule>();
	world.import<modules::ModelModule>();
	world.import<modules::MaterialModule>();
	world.import<modules::WindowModule>();

	world.module<modules::RenderingModule>();
	// Register components
	components::RegisterRenderingComponents(world);
	// Register systems
	systems::RegisterRenderingSystems(world);
	// Register events
	systems::RegisterRenderingEvents(world);

}