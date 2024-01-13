#include "ecs/material.h"

flecs::entity settlement::CreateMaterialEntity(flecs::world& world, MaterialData& data)
{
	auto entity = world.entity(data.name)
		.add<components::Material>();
	LoadMaterialData(entity, *entity.get_mut<components::Material>(), data);
	return entity;
}

flecs::entity settlement::CreateMaterialInstanceEntity(flecs::world& world, flecs::entity materialEntity)
{
	auto entity = world.entity()
		.add<components::MaterialInstance>()
		.add<components::MatRef>(materialEntity);
	return entity;
}

//honestly it might be best to create a texture component that controls the data but until that happens
void settlement::LoadTextureData(flecs::entity e, components::Material& material, cstring texturePath)
{
	material.textureData.textureData = load_image(texturePath, &material.textureData.width, &material.textureData.height, &material.textureData.channels);
}

//currently overcomplicated, due to eventual need to support multiple shader types
u32 settlement::LoadShaderData(flecs::entity e, components::Material& material, cstring _ShaderPath, ShaderType type)
{
	return CreateShader(_ShaderPath, type);
}

void settlement::LinkShaderProgram(u32& shaderProgram, u32 vertexShader, u32 fragmentShader)
{
	shaderProgram = glCreateProgram();
	glAttachShader(shaderProgram, vertexShader);
	glAttachShader(shaderProgram, fragmentShader);
	glLinkProgram(shaderProgram);
	GLint success;
	GLchar infoLog[1024];
	glGetProgramiv(shaderProgram, GL_LINK_STATUS, &success);
	if (!success)
	{
		glGetProgramInfoLog(shaderProgram, 1024, NULL, infoLog);
	}
	glDeleteShader(vertexShader);
	glDeleteShader(fragmentShader);
}

void settlement::LoadMaterialData(flecs::entity e, components::Material& material, MaterialData& data)
{
	u32 vert = LoadShaderData(e, material, data.vertexShaderPath, ShaderType::VERTEX);
	u32 frag = LoadShaderData(e, material, data.fragmentShaderPath, ShaderType::FRAGMENT);
	
	LinkShaderProgram(material.shaderProgram,vert, frag);
	
	if (data.texturePath)
	{
		LoadTextureData(e, material, data.texturePath);
	}
}