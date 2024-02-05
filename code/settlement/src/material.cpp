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
bool settlement::LoadShaderData(flecs::entity e, std::vector<u32> &shaderData, cstring _ShaderPath, ShaderType type)
{
	std::string shader_glsl = load_shader(_ShaderPath);
	shaderData = createShaderProgram(type, shader_glsl.c_str());
	//shaderData.shaderSize = shaderLiteral.size();
	//shaderData.shaderLiteral = reinterpret_cast<u32*>(shaderLiteral.data());
	return true;
}

void settlement::LinkShaderProgram(u32& shaderProgram, u32 vertexShader, u32 fragmentShader)
{
	
}

void settlement::LoadMaterialData(flecs::entity e, components::Material& material, MaterialData& data)
{
	material.error = !LoadShaderData(e, material.vertexShader, data.vertexShaderPath, ShaderType::VERTEX);
	material.error = material.error || !LoadShaderData(e, material.fragmentShader, data.fragmentShaderPath, ShaderType::FRAGMENT);
	if(material.error)
		core::LogWarn("Material failed to load shaders");
	if (data.texturePath)
	{
		LoadTextureData(e, material, data.texturePath);
	}
}