#ifndef CORE_APPLICATION_H
#define CORE_APPLICATION_H

#include "types.h"

namespace settlement
{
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

		};

		/*
		* Base class for all applications.
		*/
		class Application
		{
			bool requestedExit = false;
			s32 exitCode;

		protected:
			ApplicationState state;

		public:
			Application();
			virtual ~Application();

			bool Initialize();
			void Run();
			void Terminate();

			s32 GetExitCode() const { return exitCode; }
		};
	}
}

#endif // CORE_APPLICATION_H

