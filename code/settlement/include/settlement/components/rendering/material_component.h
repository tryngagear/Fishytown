#ifndef SETTLEMENT_COMPONENTS_MATERIAL_H
#define SETTLEMENT_COMPONENTS_MATERIAL_H

#include "headers/material.h"

#define SETTLEMENT_MATERIAL_MAX_TEXTURES 8
#define SETTLEMENT_RENDER_MAX_MATERIALS 256

namespace settlement
{
	namespace components
	{
		enum class UniformTypeFloat
		{
			NOT_IN_USE,
			INT,
			FLOAT,
			DOUBLE,
			BOOL,
			UINT
		};
		enum class UniformTypeVec
		{
			NOT_IN_USE,
			VEC1,
			VEC2,
			VEC3,
			VEC4,
			MAT2,
			MAT3,
			MAT4,
			IVEC2,
			IVEC3,
			IVEC4,
			BOOL,
			BVEC2,
			BVEC3,
			BVEC4,
			SAMPLER2D,
			SAMPLER3D,
			SAMPLERCUBE,
			SAMPLER2DSHADOW,
			SAMPLERCUBESHADOW,
			SAMPLER2DARRAY,
			SAMPLER2DARRAYSHADOW,
			SAMPLER2DMS,
			SAMPLER2DMSARRAY,
			SAMPLERBUFFER,
			SAMPLER2DRECT,
			SAMPLER1D,
			SAMPLER1DSHADOW,
			SAMPLER1DARRAY,
			SAMPLER1DARRAYSHADOW,
			SAMPLER1DARRAYSH
		};
		struct UniformDataModel
		{
			std::pair<bool, UniformTypeFloat> floatData;
			std::pair<bool, UniformTypeVec> vecData;
		};
		struct UniformDataI {
			UniformTypeFloat floatType[16];
			UniformTypeVec vecType[16];
			std::byte data[16];
			settlement::math::Vec4<std::byte> VecData[16];
		};
		/*
		* MaterialData that is used to create a material
		*/
		struct MaterialData {
			cstring texture_path;
			cstring vertex_shader_path;
			cstring fragment_shader_path;
			//UniformDataModel uniforms[16]; not dealing with uniforms rn
		};
		struct TextureData {
			uchar* texture;
			s32 width, height, channels;
		};
		/*
		* MaterialRef relationship
		*/
		struct MaterialRef {};

		/*
		* Material component
		* Holds the data needed for rendering a material
		*/
		struct Material
		{
			TextureData texture_info;
			u32 shader_handle;
			u32 texture;
			//UniformDataI uniforms;
		};
		/*
		* Materials component
		* array of materials used by renderer
		*/
		struct MaterialInstance
		{
			//UniformDataI uniforms;
		};
		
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
			TEXTURE_RECTANGLE,
		};

		void RegisterMaterialComponents(flecs::world& world);

		void CreateMaterial(Material& m,MaterialData& data);

		flecs::entity CreateMaterialEntity(flecs::world& world, cstring entityName, MaterialData& data);
		MaterialInstance CreateMaterialInstance(const Material* material);
	}
}

#endif // !SETTLEMENT_COMPONENTS_MATERIAL_H
