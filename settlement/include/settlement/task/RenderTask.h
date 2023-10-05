#ifndef RENDER_TASK_H
#define	RENDER_TASK_H

#include "SDL.h"
#include "SDL_syswm.h"

#include "bgfx/bgfx.h"
#include "bgfx/platform.h"

#include "settlement/common.h"
#include "settlement/core/Timer.h"
#include "ITask.h"

namespace Settlement
{
	namespace Task
	{
		struct RenderTaskConfig : public ITaskConfig
		{
			HWND nativeHandle;
			s32 width, height;
		};

		class RenderTask : public ITask
		{
		public:
			RenderTask() {};
			~RenderTask() {};

			bool Initialize(ITaskConfig& config);
			void Update(Core::Time time);
			void Terminate();
		};
	}
}

#endif // !RENDER_TASK_H