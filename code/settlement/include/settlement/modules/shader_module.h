#ifndef SHADER_MODULE_H
#define SHADER_MODULE_H

#include "common.h"
#include "flecs.h"

namespace settlement
{
	namespace modules
	{
		struct ShaderModule
		{
			ShaderModule(flecs::world& world);
		};

	}
}

#endif // !SHADER_MODULE_H
