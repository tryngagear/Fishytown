#ifndef SETTLEMENT_HEADERS_VERTEX_H
#define SETTLEMENT_HEADERS_VERTEX_H

#include "settlement/common.h"
#include "settlement/math_common.h"
#include "settlement/geometry_common.h"

namespace settlement
{
	struct Vertex
	{
		settlement::math::Vec3f position;
		settlement::math::Vec3f normal;
		settlement::math::Vec2f texCoords;
	};
}

#endif // !SETTLEMENT_HEADERS_VERTEX_H
