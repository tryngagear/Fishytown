#ifndef SETTLEMENT_COMPONENT_lIGHTS_H
#define SETTLEMENT_COMPONENT_lIGHTS_H

#include "flecs.h"

#include "common.h"
#include "math_common.h"

namespace settlement
{
	namespace components
	{
		struct Light
		{
			settlement::math::Vec3f color;
			float intensity;
		};

		void RegisterLightComponents(flecs::world& world);
	}
}

#endif // !SETTLEMENT_COMPONENT_lIGHTS_H
