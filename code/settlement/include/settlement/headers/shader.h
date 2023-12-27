#ifndef SETTLEMENT_SHADER_H
#define SETTLEMENT_SHADER_H

#include "flecs.h"

#include <GL/glew.h>

#include "common.h"
#include "math_common.h"
#include <settlement_core/AssetLoading/shader_loader.h>

#include <string>

namespace settlement
{
	namespace components
	{
		typedef enum ShaderType {
			VERTEX		= GL_VERTEX_SHADER,
			FRAGMENT	= GL_FRAGMENT_SHADER,
			GEOMETRY	= GL_GEOMETRY_SHADER,
			COMPUTE		= GL_COMPUTE_SHADER
		}ShaderType;

		u32 CreateShader(cstring shaderRaw, ShaderType shaderType);

		cstring LoadShader(const char* filename);
	}
}

#endif // !SETTLEMENT_SHADER_H
