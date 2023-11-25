
#include "types.h"
#include <string>
#include <fstream>

#define FALL_BACK_SHADER_PATH "code/settlement_core/src/assetLoading/shaders/fallback_shader.glsl"

cstring load_shader(const cstring* t_shader_path) const //!TEMP!
{ 
	std::ifstream _shaderFile;
	std::string _shaderCode;
	_shaderFile.exceptions (std::ifstream::failbit | std::ifstream::badbit);
	try
	{
		_shaderFile.open(shader_path);
		std::stringstream _shaderStream;
		_shaderStream << _shaderFile.rdbuf();
		_shaderFile.close();
		_shaderCode = _shaderStream.str();
	}
	catch (std::ifstream::failure& e)
	{
		printf("ERROR::SHADER::FILE_NOT_SUCCESFULLY_READ\n");
		_shaderCode = FALL_BACK_SHADER_PATH;
	}

	return _shaderCode.c_str();
}