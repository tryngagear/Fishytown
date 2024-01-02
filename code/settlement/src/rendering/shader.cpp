#include "headers/shader.h"

using namespace settlement;

u32 components::CreateShader(cstring shaderRaw, ShaderType shaderType)
{
	std::string shaderString = LoadShader(shaderRaw);
	cstring shaderCode = shaderString.c_str();
	
	u32 shader = glCreateShader(shaderType);
	glShaderSource(shader, 1, &shaderCode, NULL);
	glCompileShader(shader);

	//check for errors
	int success;
	char infoLog[1024];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {

		glGetShaderInfoLog(shader, 1024, NULL, infoLog);
		if (shaderType == ShaderType::VERTEX) {
			cstring vertShader = FALL_BACK_VERT_SHADER;
			glShaderSource(shader, 1, &vertShader, NULL);
			glCompileShader(shader);
		}
		if (shaderType == ShaderType::FRAGMENT) {
			cstring fragShader = FALL_BACK_FRAG_SHADER;
			glShaderSource(shader, 1, &fragShader, NULL);
			glCompileShader(shader);
		}
	}

	return shader;
}

std::string components::LoadShader(const char* filename)
{
	return load_shader(filename);
}

