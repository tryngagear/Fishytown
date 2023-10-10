#ifndef RENDER_TASK_H
#define	RENDER_TASK_H

#include "SDL.h"
#include "SDL_syswm.h"

#include "bgfx/bgfx.h"
#include "bgfx/platform.h"
#include "imgui.h"

#include "settlement_core/common.h"
#include "settlement_core/Timer.h"
#include "settlement_core/Subsystem.h"
#include "settlement_core/Application.h"

namespace Settlement
{
	struct RenderSubsystemConfig : public Core::ISubsystemConfig
	{
		s32 width, height;
		bgfx::RendererType::Enum rendererBackend;
	};

	class RenderSubsystem : public Core::Subsystem
	{
		RenderSubsystemConfig config;

		HWND nativeHandle;
		bgfx::ViewId mainView;

		// Events
		void OnViewSizeChanged(s32 width, s32 height);

	public:
		RenderSubsystem(Core::ISubsystemConfig& config);
		~RenderSubsystem() {};

		cstring GetName() const { return "RenderSubsystem"; }
		bool Initialize();
		void Update(Core::Time time);
		void Terminate();
		void OnEvent(SDL_Event event);
		void UpdateConfig(Core::ISubsystemConfig& config);
		
		void SetViewSize(s16 width, s16 height);
	};
}

#endif // !RENDER_TASK_H