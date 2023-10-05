#include "task/RenderTask.h"

using namespace Settlement::Task;

bool RenderTask::Initialize(ITaskConfig& config)
{
	auto renderConfig = static_cast<RenderTaskConfig&>(config);

	bgfx::renderFrame();

	bgfx::Init init;
	init.platformData.nwh = renderConfig.nativeHandle;
	init.resolution.width = renderConfig.width;
	init.resolution.height = renderConfig.height;
	init.resolution.reset = BGFX_RESET_VSYNC;

	if (!bgfx::init(init))
	{
		//ADD LOG HERE
		return false;
	}

	bgfx::setDebug(BGFX_DEBUG_TEXT);
	bgfx::setViewClear(0, BGFX_CLEAR_COLOR | BGFX_CLEAR_DEPTH, 0x303030ff, 1.0f, 0);


	return true;
}

void RenderTask::Update(Core::Time time)
{
	bgfx::setViewRect(0, 0, 0, uint16_t(800), uint16_t(600));
	bgfx::touch(0);
	bgfx::dbgTextClear();
	bgfx::dbgTextPrintf(0, 1, 0x4f, "Renderer started!");
	bgfx::frame();
}

void RenderTask::Terminate()
{

}
