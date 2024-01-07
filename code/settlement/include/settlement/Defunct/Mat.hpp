#ifndef MAT_H
#define MAT_H

#include<array>
#include "Vec.hpp"
#include "Angles.h"

namespace settlement
{
	namespace math
	{

		struct Mat4x4 {
			std::array<f32, 4> x;
			std::array<f32, 4> y;
			std::array<f32, 4> z;
			std::array<f32, 4> w;
			//Vec4f x,y,z,w; //primitive implementation just for transforms
			Mat4x4() : x({ 1.0f, 0.0f, 0.0f, 0.0f }), y({ 0.0f, 1.0f, 0.0f, 0.0f }), z({ 0.0f, 0.0f, 1.0f, 0.0f }), w({ 0.0f, 0.0f, 0.0f, 1.0f }) {}
			Mat4x4(float m) : x({ m, 0.0f, 0.0f, 0.0f }), y({ 0.0f, m, 0.0f, 0.0f }), z({ 0.0f, 0.0f, m, 0.0f }), w({ 0.0f, 0.0f, 0.0f, m }) {}
		};
		inline Mat4x4 lookAt(const Vec3f& eye, const Vec3f& center, const Vec3f& up)
		{
			Vec3f f = normalize(center - eye);
			Vec3f u = normalize(up);
			Vec3f s = normalize(cross(f, up));
			u = cross(s, f);

			Mat4x4 result;
			result.x = { s.x, u.x, -f.x, 0.0f };
			result.y = { s.y, u.y, -f.y, 0.0f };
			result.z = { s.z, u.z, -f.z, 0.0f };
			result.w = { -dot(s, eye), -dot(u, eye), dot(f, eye), 1.0f };
			return result;
		}
		
	}
}

#endif // !MAT_H
