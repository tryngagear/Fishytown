#ifndef CORE_GEOMETRY_H
#define CORE_GEOMETRY_H

#include <cmath>

namespace Settlement
{
	namespace Geometry
	{
		inline const float pythagoras(const float a, const float b) { return sqrtf(a * a + b * b); }  
	}
}

#endif // !CORE_GEOMETRY_H
