#include "ecs/window.h"
#include "SDL2/SDL.h"

using namespace settlement;


void systems::WindowUpdateSystem(flecs::entity e, components::Window& window)
{
	
}

void systems::WindowOnEventSystem(flecs::iter& it, size_t i, components::Window& window)
{
	auto event = static_cast<WindowEvent*>(it.param());
	if(event->windowId != window.windownId)
		return;

	auto eventType = it.event().name();
	if (eventType == events::OnWindowResize::Name())
	{
		//auto resizeEvent = static_cast<events::OnWindowResize*>(event);
	}
}
