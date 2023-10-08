#include "settlement/task/RenderTask.h"

using namespace Settlement::Task;

RenderTask::RenderTask()
{
	viewWidth = 0;
	viewHeight = 0;
	nativeHandle = nullptr;
	mainView = 0;
}

bool RenderTask::Initialize(ITaskConfig& config)
{
	auto renderConfig = static_cast<RenderTaskConfig&>(config);

	bgfx::renderFrame();

	bgfx::Init init;
	init.platformData.nwh = renderConfig.nativeHandle;
	init.resolution.width = renderConfig.width;
	init.resolution.height = renderConfig.height;
	init.resolution.reset = BGFX_RESET_VSYNC;
	init.type = renderConfig.rendererBackend;

	nativeHandle = renderConfig.nativeHandle;
	viewWidth = renderConfig.width;
	viewHeight = renderConfig.height;

	if (!bgfx::init(init))
	{
		Logger::critical("Failed to initialize bgfx");
		return false;
	}

	bgfx::setDebug(BGFX_DEBUG_TEXT);
	bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030ff, 1.0f, 0);

	return true;
}

void RenderTask::Update(Engine::Time time)
{
	bgfx::setViewRect(mainView, 0, 0, viewWidth, viewHeight);
	bgfx::touch(0);
	bgfx::dbgTextClear();
	bgfx::dbgTextPrintf(0, 1, 0x4f, "Renderer started!");
	bgfx::frame();
}

void RenderTask::Terminate()
{
	bgfx::shutdown();
}

void RenderTask::OnViewSizeChanged(s32 width, s32 height)
{
	//implicit downcast to s16
	viewWidth = width;
	viewHeight = height;
}
