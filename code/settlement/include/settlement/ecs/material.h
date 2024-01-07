#ifndef SETTLEMENT_ECS_MATERIAL_H
#define SETTLEMENT_ECS_MATERIAL_H

#include "headers/material.h"

namespace settlement
{
	enum class TextureShape
	{
		TEXTURE_1D,
		TEXTURE_1D_ARRAY,
		TEXTURE_2D,
		TEXTURE_2D_MULTISAMPLE,
		TEXTURE_2D_ARRAY,
		TEXTURE_2D_MULTISAMPLE_ARRAY,
		TEXTURE_3D,
		TEXTURE_CUBE_MAP,
		TEXTURE_CUBE_MAP_ARRAY,
		TEXTURE_RECTANGLE
	};
	namespace components
	{
		struct UniformBufferObject
		{
			s32[16] uniforms; //will expand later, for now just an array
		};

		/*
		* Texture data for a material
		* Not a component, just a struct
		*/
		struct TextureData
		{
			u32 textureID;
			uchar* textureData;
			u32 width, height, channels;
		};

		struct Material
		{
			TextsureData textureData;
			u32 shaderProgram;
		};
		
		//for instanced materials, default behavior for now until deffered rendering is implemented
		struct MaterialInstance
		{
			UniformBufferObject ubo;
		};
	}

	namespace systems
	{
		void MaterialUpdateSystem(flecs::entity e, components::Material material);
		void MaterialUpdateInstanceSystem(flecs::entity e, components::MaterialInstance materialInstance);
	
		void MaterialOnEventSystem(flecs::iter& it, size_t event ,components::Material& material);
	}

	namespace events
	{
		struct OnMaterialChangedEvent{};
		struct MaterialInstanceOnMaterialChangedEvent{};
	/*
	* Contains material creation data
	* this is only used during material creation
	*/
	struct MaterialData
	{
		cstring texturePath;
		cstring vertexShaderPath;
		cstring fragmentShaderPath;
	};

	flecs::entity CreateMaterialEntity(flecs::world& world, MaterialData& data);
	flecs::entity CreateMaterialInstanceEntity(flecs::world& world, flecs::entity materialEntity);
	
	protected:
		void LoadTextureData(flecs::entity e, components::Material& material, MaterialData& data);
		void LoadShaderData(flecs::entity e, components::Material& material, MaterialData& data);
		void LoadMaterialData(flecs::entity e, components::Material& material, MaterialData& data);
		u32 LinkShaderProgram(u32 vertexShader, u32 fragmentShader);
	}
}

#endif // !SETTLEMENT_ECS_MATERIAL_H
