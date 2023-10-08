#ifndef WINDOW_H
#define WINDOW_H

#include <memory>

#include "SDL.h"
#include "SDL_syswm.h"

#include "settlement/common.h"
#include "settlement/task/RenderTask.h"

namespace Settlement
{
	namespace Engine
	{
		/*
		* Window class
		* Wrapper for SDL_Window
		*/
		class Window
		{
			const char* title;

			s32 x, y;
			s32 width, height;
			SDL_WindowFlags flags;

			SDL_Window* window;
			Task::TaskPtr renderTask;

		public:
			Window();
			~Window();

			bool Initialize();
			void Destroy();

			void OnEvent(SDL_Event& event);

			void SetTitle(const char* title) { this->title = title; }
			void SetPosition(s32 x, s32 y) { this->x = x; this->y = y; }
			void SetSize(s32 w, s32 h) { width = w; height = h; }

			void SetRenderTask(Task::TaskPtr renderTask) { this->renderTask = renderTask; }

			bool IsInitialized() const { return window != nullptr; }
			SDL_Window* GetWindow() const { return window; }

			HWND GetNativeHandle() const;
			const char* GetTitle() const { return title; }
			s32 GetPositionX() const { return x; }
			s32 GetPositionY() const { return y; }
			s32 GetWidth() const { return width; }
			s32 GetHeight() const { return height; }
		};
	}
}

#endif // WINDOW_H