#include "AssetLoading/shader_loader.h"

#include "settlement_core/types.h"

#include "stb_image.h"
#include <string>
#include <fstream>
#include <sstream>
#define STB_IMAGE_IMPLEMENTATION
#include "third_party/stb_image.h"

std::string load_shader(const cstring t_shader_path) //!TEMP!
{
	std::ifstream _shaderFile;
	std::string _shaderCode;
	_shaderFile.exceptions(std::ifstream::failbit | std::ifstream::badbit);
	try
	{
		_shaderFile.open(t_shader_path);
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
	const char* _shaderCodeCStr = _shaderCode.c_str();
	return _shaderCodeCStr;
}

uchar* load_image(const cstring t_image_path, int* t_width, int* t_height, int* t_nrChannels)
{
	stbi_set_flip_vertically_on_load(true);
	uchar* _data = stbi_load(t_image_path, t_width, t_height, t_nrChannels, 0);
	if (!_data)
	{
		printf("ERROR::TEXTURE::FAILED_TO_LOAD_TEXTURE\n");
	}
	return _data;
}

void free_image(uchar* t_image)
{
	stbi_image_free(t_image);
}