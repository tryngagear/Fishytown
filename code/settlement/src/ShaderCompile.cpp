#include "settlement/ShaderCompile.h"

#include "modules/shader_module.h"
#include "components/shader_component.h"

using namespace settlement;

u32 ShaderCompiler::CompileShader(const char* vertexShaderPath, const char* fragmentShaderPath)
{
	world.import<modules::ShaderModule>();
	cstring vertexShaderCode = LoadShader(vertexShaderPath);
	cstring fragmentShaderCode = LoadShader(fragmentShaderPath);
	u32 _vertex, _fragment;
	u32 shaderProgram = 0;
#ifdef OPENGL
	_vertex = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(_vertex, 1, &vertexShaderCode, NULL);
	glCompileShader(_vertex);
	//check for errors
	_fragment = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(_fragment, 1, &fragmentShaderCode, NULL);
	glCompileShader(_fragment);
	//check for errors
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, _vertex);
	glAttachShader(shaderProgram, _fragment);
	glLinkProgram(shaderProgram);
	//check for errors
	glDeleteShader(_vertex);
	glDeleteShader(_fragment);
#endif // OPENGL
	return shaderProgram;
}

cstring ShaderCompiler::LoadShader(const char* filename) {
	return load_shader(filename);
}

ShaderCompiler::ShaderCompiler(){}

ShaderCompiler::~ShaderCompiler(){}