#include "modules/shader_module.h"
#include "components/shader_component.h"
#include "systems/rendering/shader_system.h"

using namespace settlement::modules;

ShaderModule::ShaderModule(flecs::world& world) 
{
	//register components
	world.component<components::Shader>();
}
