#ifndef MAT_H
#define MAT_H

#include<array>
#include "Vec.hpp"
#include "Angles.h"

namespace settlement
{
	namespace math
	{
		/*****MAT TEMPLATE STRUCT*****/
		struct Mat4x4 {
			std::array<f32, 4> x;
			std::array<f32, 4> y;
			std::array<f32, 4> z;
			std::array<f32, 4> w;
			//Vec4f x,y,z,w; //primitive implementation just for transforms
			Mat4x4() : x({ 1.0f, 0.0f, 0.0f, 0.0f }), y({ 0.0f, 1.0f, 0.0f, 0.0f }), z({ 0.0f, 0.0f, 1.0f, 0.0f }), w({ 0.0f, 0.0f, 0.0f, 1.0f }) {}
			Mat4x4(float m) : x({ m, 0.0f, 0.0f, 0.0f }), y({ 0.0f, m, 0.0f, 0.0f }), z({ 0.0f, 0.0f, m, 0.0f }), w({ 0.0f, 0.0f, 0.0f, m }) {}
		};
		/*****MAT OPERATORS*****/
		/*****MAT FUNCTIONS*****/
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

		inline Mat4x4 perspective(const float& fov, const float& aspect, const float& near_f, const float& far_f)
		{
			Mat4x4 result;
			float q = tanf(toRadians(fov)/2);
			float a = 1/(aspect * q);
			float b = 1/q;
			float c = (far_f + near_f) / (far_f - near_f);
			float d = (2 * far_f * near_f) / (far_f - near_f);
			result.x = { a	 , 0.0f, 0.0f, 0.0f };
			result.y = { 0.0f, b   , 0.0f, 0.0f };
			result.z = { 0.0f, 0.0f, c   , 1.0f };
			result.w = { 0.0f, 0.0f, d   , 0.0f };
			return result;
		}

	}
}

#endif // !MAT_H
