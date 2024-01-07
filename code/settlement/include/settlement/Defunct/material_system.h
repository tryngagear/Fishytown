#ifndef SETTLEMENT_SYSTEMS_MATERIAL_H
#define SETTLEMENT_SYSTEMS_MATERIAL_H

#include "components/rendering/material_component.h"

namespace settlement {

	namespace systems {
		void MaterialOnAddSystem(flecs::entity e, components::Material& material);

		u32 LinkShader(u32 vertexShader, u32 fragmentShader);

		void RegisterMaterialsSystems(flecs::world& world);

		void RegisterMaterialsEvents(flecs::world& world);
		
	}
}

#endif // !SETTLEMENT_SYSTEMS_MATERIAL_H
