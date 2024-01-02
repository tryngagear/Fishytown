#ifndef SETTLEMENT_SHADER_H
#define SETTLEMENT_SHADER_H

#include "flecs.h"

#include <GL/glew.h>

#include "common.h"
#include "math_common.h"
#include <settlement_core/AssetLoading/shader_loader.h>

#include <string>

#define FALL_BACK_VERT_SHADER "#version 330 core\n" "layout (location = 0) in vec3 aPos;\n" "void main()\n" "{\n" "gl_Position = vec4(aPos.x, aPos.y, aPos.z, 1.0);\n" "}\0"
#define FALL_BACK_FRAG_SHADER "#version 330 core\n" "out vec4 FragColor;\n" "void main()\n" "{\n" "FragColor = vec4(1.0f, 0.5f, 0.2f, 1.0f);\n" "}\n\0"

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

		std::string LoadShader(const char* filename);
	}
}

#endif // !SETTLEMENT_SHADER_H
