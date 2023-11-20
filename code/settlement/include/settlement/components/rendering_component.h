#ifndef SETTLEMENT_COMPONENTS_RENDERING_H
#define SETTLEMENT_COMPONENTS_RENDERING_H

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
	}
}


#endif // SETTLEMENT_COMPONENTS_RENDERING_H