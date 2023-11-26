#ifndef SETTLEMENT_COMPONENTS_RENDERING_H
#define SETTLEMENT_COMPONENTS_RENDERING_H

#include <settlement_core/types.h>

namespace settlement
{
	namespace components
	{
		/*
		* Renderer component
		* Singleton component that holds all the data needed for rendering
		*/
		struct Renderer
		{

		};

		/*
		* Renderable component
		* Serves as a tag for the rendering system on which entities to render
		* No entity should have more than one of these
		*/
		struct Renderable{};

		/*
		* DrawObject component
		* Holds the data needed for rendering
		* An entity can have multiple of these
		*/
		struct DrawObject
		{

		};

		/*
		* Mesh component
		* Holds the data needed for rendering a mesh
		*/
		struct Mesh
		{

		};

		/*
		* Static mesh component
		* Used for meshes that do not change
		*/
		struct StaticMesh : public Mesh
		{

		};

		/*
		* Material component
		* Holds the data needed for rendering a material
		*/
		struct Material
		{
			u32 shader_handle;
		};

		struct Texture
		{

		};
	}
}


#endif // SETTLEMENT_COMPONENTS_RENDERING_H