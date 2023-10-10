#include "settlement/RenderSubsystem.h"

using namespace Settlement;

RenderSubsystem::RenderSubsystem(Core::ISubsystemConfig& config) : Core::Subsystem(config)
{
	auto renderConfig = static_cast<RenderSubsystemConfig&>(config);

	this->config.width = renderConfig.width;
	this->config.height = renderConfig.height;
	this->config.rendererBackend = renderConfig.rendererBackend;

	mainView = 0;
}

bool RenderSubsystem::Initialize()
{
	bgfx::renderFrame();

	bgfx::Init init;
	init.platformData.nwh = nativeHandle;
	init.resolution.width = config.width;
	init.resolution.height = config.height;
	init.resolution.reset = BGFX_RESET_VSYNC;
	init.type = config.rendererBackend;

	if (!bgfx::init(init))
	{
		Logger::critical("Failed to initialize bgfx");
		return false;
	}

	bgfx::setDebug(BGFX_DEBUG_TEXT);
	bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030ff, 1.0f, 0);

	return true;
}

void RenderSubsystem::Update(Core::Time time)
{
	bgfx::setViewRect(mainView, 0, 0, config.width, config.height);
	bgfx::touch(0);
	bgfx::dbgTextClear();
	bgfx::dbgTextPrintf(0, 1, 0x4f, "Renderer started!");
	bgfx::frame();
}

void RenderSubsystem::Terminate()
{
	bgfx::shutdown();
}

void RenderSubsystem::UpdateConfig(Core::ISubsystemConfig& config)
{
	auto renderConfig = static_cast<RenderSubsystemConfig&>(config);

	//Move config to local member
	this->config.width = renderConfig.width;
	this->config.height = renderConfig.height;
	this->config.rendererBackend = renderConfig.rendererBackend;

	bgfx::reset(renderConfig.width, renderConfig.height, BGFX_RESET_VSYNC);
}

void RenderSubsystem::OnEvent(SDL_Event event)
{

}

void RenderSubsystem::OnViewSizeChanged(s32 width, s32 height)
{
	//implicit downcast to s16
	config.width = width;
	config.height = height;
}
