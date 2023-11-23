#ifndef VEC_3_H
#define VEC_3_H

#include <cmath>

#include "types.h"

namespace Core {
	
	/*****VEC3 UNSIGNED INT STRUCTS*****/
	struct Vec3u8	{ u8	x, y, z; };
	struct Vec3u16	{ u16	x, y, z; };
	struct Vec3u32	{ u32	x, y, z; };
	struct Vec3u64	{ u64	x, y, z; };
	/*****VEC3 SIGNED INT STRUCTS*****/
	struct Vec3s8	{ s8	x, y, z; };
	struct Vec3s16	{ s16	x, y, z; };
	struct Vec3s32  { s32	x, y, z; };
	struct Vec3u64  { s64	x, y, z; };
	/*****VEC3 FLOAT STRUCTS*****/
	struct Vec3f32	{ f32	x, y, z; };
	struct Vec3f64  { f64	x, y, z; };

	/*****VEC3 TYPEDEF VARIANTS*****/
	typedef struct	Vec3i 		Vec3s32;
	typedef struct	Vec3f		Vecf32;


	typedef struct	position	Vec3f;
	typedef struct	rotation	Vec3f;
	typedef struct	scale		Vec3f;

	typedef struct	Colori 		Vec3u8;
	typedef struct  Colorf		Vec3f;

	/*****VEC3 FUNCTIONS*****/
	inline Vec3f operator+(const Vec3f& a, const Vec3f& b) { return Vec3f{ a.x + b.x, a.y + b.y, a.z + b.z }; }
	inline Vec3f operator-(const Vec3f& a, const Vec3f& b) { return Vec3f{ a.x - b.x, a.y - b.y, a.z - b.z }; }
	inline Vec3f operator*(const Vec3f& a, const Vec3f& b) { return Vec3f{ a.x * b.x, a.y * b.y, a.z * b.z }; }
	
	inline Vec3i operator+(const Vec3i& a, const Vec3i& b) { return Vec3i{ a.x + b.x, a.y + b.y, a.z + b.z }; }
	inline Vec3i operator-(const Vec3i& a, const Vec3i& b) { return Vec3i{ a.x - b.x, a.y - b.y, a.z - b.z }; }
	inline Vec3i operator*(const Vec3i& a, const Vec3i& b) { return Vec3i{ a.x * b.x, a.y * b.y, a.z * b.z }; }

	inline Vec3f operator+(const Vec3f& a, const f32& b) { return Vec3f{ a.x + b, a.y + b, a.z + b }; }
	inline Vec3f operator-(const Vec3f& a, const f32& b) { return Vec3f{ a.x - b, a.y - b, a.z - b }; }
	inline Vec3f operator*(const Vec3f& a, const f32& b) { return Vec3f{ a.x * b, a.y * b, a.z * b }; }
	inline Vec3f operator/(const Vec3f& a, const f32& b) { return Vec3f{ a.x / b, a.y / b, a.z / b }; }

	inline Vec3i operator+(const Vec3i& a, const s32& b) { return Vec3i{ a.x + b, a.y + b, a.z + b }; }
	inline Vec3i operator-(const Vec3i& a, const s32& b) { return Vec3i{ a.x - b, a.y - b, a.z - b }; }
	inline Vec3i operator*(const Vec3i& a, const s32& b) { return Vec3i{ a.x * b, a.y * b, a.z * b }; }

	inline Vec3f operator+(const Vec3f& a, const Vec3i& b) { return Vec3f{ a.x + b.x, a.y + b.y, a.z + b.z }; }
	inline Vec3f operator-(const Vec3f& a, const Vec3i& b) { return Vec3f{ a.x - b.x, a.y - b.y, a.z - b.z }; }
	inline Vec3f operator*(const Vec3f& a, const Vec3i& b) { return Vec3f{ a.x * b.x, a.y * b.y, a.z * b.z }; }

	inline Vec3i operator+(const Vec3i& a, const Vec3f& b) { return Vec3f{ a.x + b.x, a.y + b.y, a.z + b.z }; }
	inline Vec3i operator-(const Vec3i& a, const Vec3f& b) { return Vec3f{ a.x - b.x, a.y - b.y, a.z - b.z }; }
	inline Vec3i operator*(const Vec3i& a, const Vec3f& b) { return Vec3f{ a.x * b.x, a.y * b.y, a.z * b.z }; }

	inline Vec3f normalize(const Vec3f& a) { return a / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
	inline Vec3f cross(const Vec3f& a, const Vec3f& b) { return Vec3f{ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.z }; }
	inline f32 dot(const Vec3f& a, const Vec3f& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
	inline f32 length(const Vec3f& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
	inline f32 distance(const Vec3f& a, const Vec3f& b) { return length(a - b); }
	inline f32 angle(const Vec3f& a, const Vec3f& b) { return acosf(dot(a, b) / (length(a) * length(b))); }

	inline Vec3i normalize(const Vec3i& a) { return a / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
	inline Vec3i cross(const Vec3i& a, const Vec3i& b) { return Vec3i{ a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.z }; }
	inline s32 dot(const Vec3i& a, const Vec3i& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
	inline s32 length(const Vec3i& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
	inline s32 distance(const Vec3i& a, const Vec3i& b) { return length(a - b); }
	inline s32 angle(const Vec3i& a, const Vec3i& b) { return acosf(dot(a, b) / (length(a) * length(b))); }
}

#endif // !VEC_3_H
