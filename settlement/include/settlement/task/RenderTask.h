#ifndef RENDER_TASK_H
#define	RENDER_TASK_H

#include "SDL.h"
#include "SDL_syswm.h"

#include "bgfx/bgfx.h"
#include "bgfx/platform.h"
#include "imgui.h"

#include "settlement/common.h"
#include "settlement/engine/Timer.h"
#include "ITask.h"

namespace Settlement
{
	namespace Task
	{
		struct RenderTaskConfig : public ITaskConfig
		{
			HWND nativeHandle;
			s32 width, height;
			bgfx::RendererType::Enum rendererBackend;
		};

		class RenderTask : public ITask
		{
			u16 viewWidth, viewHeight;

			HWND nativeHandle;
			bgfx::ViewId mainView;

		public:
			RenderTask();
			~RenderTask() {};

			bool Initialize(ITaskConfig& config);
			void Update(Engine::Time time);
			void Terminate();

			void OnViewSizeChanged(s32 width, s32 height);
		};
	}
}

#endif // !RENDER_TASK_H