#ifndef SETTLEMENT_COMPONENTS_SHADER_H
#define SETTLEMENT_COMPONENTS_SHADER_H

#include "common.h"

#include <string>

namespace settlement
{
	namespace components
	{
		/*
		* Shader component
		* Contains the shader source code
		* materials cannot have more than one shader
		*/
		struct Shader{
			std::string name;
			cstring vertex_shader;
			cstring geometry_shader;
			cstring fragment_shader;
		};

		/*
		*	Compute Shader component
		*	Contains a compute shader	
		*/
		struct ComputeShader{
			std::string name;
			cstring compute_shader;
		};
	}
}

#endif // !SETTLEMENT_COMPONENTS_SHADER_H
