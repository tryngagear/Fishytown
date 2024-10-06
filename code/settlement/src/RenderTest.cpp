#include "settlement/RenderTest.h"
#include "SDL2/SDL.h"
#include <iostream>

#include "rendering/Vulkan/settlement_vk.h"
//#include "rendering/Vulkan/settlement_vk_render_pipeline.h"

#include "modules/window_module.h"
#include "modules/render_module.h"
#include "ecs/window.h"
#include "ecs/render.h"

using namespace settlement;

bool RenderTest::InitializeSimulation()
{
	world.import<modules::WindowModule>();
	world.import<modules::RenderModule>();

	// Create main window entity
	auto windowSettings = WindowSettings{
		config.windowTitle,
		config.width,
		config.height,
		SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE | SDL_WINDOW_VULKAN
	};

	auto window = CreateWindowEntity(world, "MainWindow", windowSettings);	
	SetMainWindow(window);

	core::LogDebug("Main Window created!");

	MaterialData materialData = {
		"TestMaterial",
		"C:/RandomProjects/fishytown/code/tests/render_test/assets/gcos.jpg",
		"C:/RandomProjects/fishytown/code/tests/render_test/assets/shaders/basic_vert.vert",
		"C:/RandomProjects/fishytown/code/tests/render_test/assets/shaders/basic_frag.frag"
	};

	//vulkan_renderer renderer;
	if (!InitializeVulkanRenderer(window.get<components::Window>(), renderer)) {
		exitCode = -1;
		return false;
	}
	core::LogDebug("Vulkan Renderer initialized!");
	auto material = CreateMaterialEntity(world, materialData);
	auto tempmat = material.get<components::Material>();
	/*
	if (!vk_create_render_pass(renderer)) {
		core::LogError("Failed to create render pass");
		return false;
	}

	VkShaderModule vertShaderModule = vk_create_shader_module(renderer.device, tempmat->vertexShader);
	VkShaderModule fragShaderModule = vk_create_shader_module(renderer.device, tempmat->fragmentShader);

	vk_create_render_pipeline(renderer, vertShaderModule, fragShaderModule);
	*/

	if (!CreateGraphicsPipeline(renderer, tempmat->vertexShader, tempmat->fragmentShader)) {
		core::LogError("Failed to create graphics pipeline");
		return false;
	}

	this->windowTable = window.table();

// Create test scene
	CreateTestScene();

	return true;
}

void RenderTest::TerminateSimulation()
{

}

void RenderTest::PoolEvents()
{
	SDL_Event event;

	while (SDL_PollEvent(&event))
	{
		switch (event.type)
		{
			case SDL_WINDOWEVENT:
			{
				HandleWindowEvent(event);
				break;
			}

		case SDL_QUIT:
			world.quit();
			exitRequested = true;
			break;
		}
	}
}

void RenderTest::HandleWindowEvent(SDL_Event& event)
{
	auto it = world.query<components::Window>();
	switch (event.window.event)
	{
		case SDL_WINDOWEVENT_RESIZED:
		{
			auto resizeEvent = events::OnWindowResize();
			resizeEvent.windowId = event.window.windowID;
			resizeEvent.width = event.window.data1;
			resizeEvent.height = event.window.data2;

			this->world.event<events::OnWindowResize>()
				.id<components::Window>()
				.table(this->windowTable)
				.ctx(resizeEvent)
				.emit();
			break;
		}
	}
}

RenderTest::RenderTest()
{

}

RenderTest::~RenderTest()
{

}

bool RenderTest::Initialize(core::ApplicationConfig config)
{
	if (!Application::Initialize(config)) {
		core::LogError("Failed to initialize Application");
		return false;
	}

	// Init SDL2
	if (!InitSDL(SDL_INIT_EVERYTHING)) {
		//TODO: Log error
		core::LogError("Failed to initialize SDL2");
		return false;
	}	
	if (!InitializeSimulation()) {
		core::LogError("Failed to initialize Simulation");
		return false;
	}

}

void RenderTest::Update()
{
	while (!exitRequested)
	{	
		PoolEvents();
		world.progress();
		VulkanDrawFrame(renderer);
	}
}

void RenderTest::Shutdown()
{
	TerminateSimulation();
	vk_destroy_renderer(renderer);
	QuitSDL();
}

void RenderTest::CreateTestScene() 
{

	//scenes.insert(std::make_pair("TestScene", std::make_unique<Scene>()));
}