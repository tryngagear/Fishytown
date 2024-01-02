#ifndef SETTLEMENT_ECS_3D_H
#define SETTLEMENT_ECS_3D_H

#include "flecs.h"

namespace settlement
{
    namespace components
    {
        /*
		* Mesh component
		* Holds mesh data
		*/
		struct Mesh
		{

		};

        struct MeshInstance
        {
            flecs::entity_t meshID;
        };
    }
}

#endif // SETTLEMENT_ECS_3D_H