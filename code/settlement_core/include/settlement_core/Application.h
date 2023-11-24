#ifndef CORE_APPLICATION_H
#define CORE_APPLICATION_H

#include "types.h"

namespace core
{
	enum class ApplicationState
	{
		Standby,
		Running,
		Terminated
	};

	struct ApplicationConfig
	{
		cstring windowTitle;
		u32 width, height;
	};

	/*
	* Base class for all applications.
	*/
	class Application
	{
	protected:
		bool exitRequested = false;
		s32 exitCode;

		ApplicationConfig config{};
		ApplicationState state;

		void CreateConsole();
		void DestroyConsole();

		bool InitSDL(u32 flags);
		void QuitSDL();

		virtual void HandleEvents() = 0;

	public:
		Application();
		virtual ~Application();

		virtual bool Initialize(ApplicationConfig config);
		virtual void Update() = 0;
		virtual void Shutdown() = 0;

		s32 GetExitCode() const { return exitCode; }
		virtual cstring GetApplicationName() const = 0;
	};
}

#endif // CORE_APPLICATION_H

