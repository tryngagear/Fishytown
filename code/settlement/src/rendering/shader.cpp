#include "headers/shader.h"

using namespace settlement;

u32 components::CreateShader(cstring shaderRaw, ShaderType shaderType)
{
	cstring shaderCode = LoadShader(shaderRaw);
	u32 shader = glCreateShader(shaderType);
	glShaderSource(shader, 1, &shaderRaw, NULL);
	glCompileShader(shader);

	//check for errors
	int success;
	char infoLog[512];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		glGetShaderInfoLog(shader, 512, NULL, infoLog);
	
		return 0;
	}

	return shader;
}

cstring components::LoadShader(const char* filename)
{
	return load_shader(filename);
}

