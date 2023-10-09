#ifndef RENDER_TASK_H
#define	RENDER_TASK_H

#include "SDL.h"
#include "SDL_syswm.h"

#include "bgfx/bgfx.h"
#include "bgfx/platform.h"
#include "imgui.h"

#include "settlement_core/common.h"
#include "settlement_core/Timer.h"
#include "settlement_core/ISubsystem.h"

namespace Settlement
{
	struct RenderTaskConfig : public Core::ISubsystemConfig
	{
		HWND nativeHandle;
		s32 width, height;
		bgfx::RendererType::Enum rendererBackend;
	};

	class RenderTask : public Core::ISubsystem
	{
		u16 viewWidth, viewHeight;

		HWND nativeHandle;
		bgfx::ViewId mainView;

	public:
		RenderTask();
		~RenderTask() {};

		bool Initialize(Core::ISubsystemConfig& config);
		void Update(Core::Time time);
		void Terminate();

		void OnViewSizeChanged(s32 width, s32 height);
	};
}

#endif // !RENDER_TASK_H