#ifndef GRAPHICS_MATH_H
#define GRAPHICS_MATH_H

#include "Vec.hpp"
#include "constants.h"

namespace settlement 
{
	namespace math 
	{
		/*****Color Creation Code*****/
		inline RGBAf make_colorf(u8 r, u8 g, u8 b, u8 a = 255) {	return { r / 255.0f, g / 255.0f, b / 255.0f, a / 255.0f }; }
		inline RGBAf make_colorf(u32 color) { return { ((color >> 24) & 0xFF) / 255.0f, ((color >> 16) & 0xFF) / 255.0f, ((color >> 8) & 0xFF) / 255.0f, (color & 0xFF) / 255.0f }; }
		inline RGBAf make_colorf(u32 color, u8 a) { return { ((color >> 24) & 0xFF) / 255.0f, ((color >> 16) & 0xFF) / 255.0f, ((color >> 8) & 0xFF) / 255.0f, a / 255.0f }; }
		inline RGBAf make_colorf(f32 r, f32 g, f32 b, f32 a = 1.0f) { return { r, g, b, a }; }

		inline RGBAi make_colori(u8 r, u8 g, u8 b, u8 a = 255) { return { r, g, b, a }; }
		inline RGBAi make_colori(u32 color) { return { (u8)(color & 0x000000FF), (u8)((color & 0x0000FF00) >> 8), (u8)((color  & 0x00FF0000) >> 16), (u8)((color & 0xFF000000) >> 24) }; }
		inline RGBAi make_colori(u32 color, u8 a) { return { (u8)(color & 0x000000FF), (u8)((color & 0x0000FF00) >> 8), (u8)((color  & 0x00FF0000) >> 16), a }; } //no promises
		inline RGBAi make_colori(f32 r, f32 g, f32 b, f32 a = 1.0f) { return { (u8)(r * 255), (u8)(g * 255), (u8)(b * 255), (u8)(a * 255) }; }

		/*****Color Conversion Code*****/
		inline RGBAf to_colorf(RGBAi color) { return { color.r / 255.0f, color.g / 255.0f, color.b / 255.0f, color.w / 255.0f }; }
		inline RGBAi to_colori(RGBAf color) { return { (u8)(color.r * 255), (u8)(color.g * 255), (u8)(color.b * 255), (u8)(color.a * 255) }; }

		/*****ANGLES*****/
		inline const float toRadians(const float degrees) { return degrees * (PI / 180.0f); }
		inline const float toDegrees(const float radians) { return radians * (180.0f / PI); }
	}
}

#endif // !GRAPHICS_MATH_H
