#ifndef SHADER_COMPILE_H
#define SHADER_COMPILE_H

#include "common.h"
#include "flecs.h"

#ifdef OPENGL
#include <GL/glew.h>
#endif // OPENGL

#include "settlement_core/AssetLoading/shader_loader.hpp"

namespace settlement
{
	class ShaderCompiler
	{
	
		flecs::world world; //pointer to editor world
	public:
		ShaderCompiler();
		~ShaderCompiler();

		u32 CompileShader(const char* vertexShader, const char* fragmentShader);
		cstring LoadShader(const char* filename);
	};
}

#endif // !SHADER_COMPILE_H
