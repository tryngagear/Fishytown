#include "headers/_shader.h"

u32 settlement::CreateShader(cstring sPath, ShaderType sType)
{
	cstring shaderCode = load_shader(sPath);
	u32 shader = glCreateShader(sType);
	glShaderSource(shader, 1, &shaderCode, NULL);
	glCompileShader(shader);

	//check for errors
	int success;
	char infoLog[1024];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &success);
	if (!success) {
		cstring failShader;
		glGetShaderInfoLog(shader, 1024, NULL, infoLog);
		if (sType == ShaderType::VERTEX) {
			failShader = FALL_BACK_VERT_SHADER;
		}
		if (sType == ShaderType::FRAGMENT) {
			failShader = FALL_BACK_FRAG_SHADER;
		}
		glShaderSource(shader, 1, &failShader, NULL);
		glCompileShader(shader);
	}

	return shader;
}
