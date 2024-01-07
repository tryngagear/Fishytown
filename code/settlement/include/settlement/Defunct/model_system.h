#ifndef SETTLEMENT_SYSTEMS_MODEL_H
#define SETTLEMENT_SYSTEMS_MODEL_H

#include "flecs.h"

#include "components/rendering/mesh_component.h"
#include "common.h"

namespace settlement
{
	namespace systems
	{
		void MeshOnSetSystem(flecs::entity e, components::Mesh& mesh);
		void ModelSystem(flecs::entity e, components::Mesh& mesh);
		void RegisterModelSystem(flecs::world& world);
		void RegisterModelEvents(flecs::world& world);

		void DrawMesh(flecs::entity& e, components::Mesh& mesh);
	}
}

#endif // !SETTLEMENT_SYSTEMS_MODAL_H
