#ifndef ANGLES_MATH_H
#define ANGLES_MATH_H

#include "constants.h"

namespace settlement
{
	namespace math
	{
		/*****ANGLES*****/
		inline const float toRadians(const float degrees) { return degrees * (PI / 180.0f); }
		inline const float toDegrees(const float radians) { return radians * (180.0f / PI); }
	}
}

#endif // !ANGLES_MATH_H
