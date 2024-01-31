#include "ecs/material.h"
#include "rendering/Vulkan/settlement_vk_shader_compiler.h"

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
	std::string shader_glsl = load_shader(_ShaderPath);
	glslang::TShader shader(EShLanguage::EShLangVertex);
	if (!vk_create_shader(shader, type, shader_glsl.c_str(), material.spirv)) {
		return -1;
	}

	auto temp = material;
	return 0;
	//return CreateShader(_ShaderPath, type);
}

void settlement::LinkShaderProgram(u32& shaderProgram, u32 vertexShader, u32 fragmentShader)
{
	
}

void settlement::LoadMaterialData(flecs::entity e, components::Material& material, MaterialData& data)
{
	u32 vert = LoadShaderData(e, material, data.vertexShaderPath, ShaderType::VERTEX);
	if (vert == -1) {
		material.error = true;
	}
	else
	{
		material.error = false;
	}
	//u32 frag = LoadShaderData(e, material, data.fragmentShaderPath, ShaderType::FRAGMENT);
	
	//LinkShaderProgram(material.shaderProgram,vert, frag);
	
	if (data.texturePath)
	{
		LoadTextureData(e, material, data.texturePath);
	}
}