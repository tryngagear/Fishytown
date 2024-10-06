#ifndef VEC_3_H
#define VEC_3_H

#include <cmath>

#include "settlement_core/types.h"
#define CGLM_USE_ANONYMOUS_STRUCT
#include "cglm/cglm.h"
#include "cglm/quat.h"
//#include "cglm/types-struct.h"
#define VEC3_ZERO	GLM_VEC3_ZERO_INIT
#define VEC3_ONE	GLM_VEC3_ONE_INIT

namespace settlement
{
	namespace  math
	{
	/************************************/
	/*	    VEC WRAPPER CLASSES			*/
	/************************************/
		/*****Vec2 Struct*******/
		struct Vec2f { vec2 xy; };
		struct Vec2i { vec2 xy; };
		/*****Vec3 Struct*******/
		typedef union Vec3f {
			vec3 raw;
			struct {
				float x;
				float y;
				float z;
			};
			struct {
				float r;
				float g;
				float b;
			};
			float operator[](int i) const { return raw[i]; }
			float& const operator[](int i) { return raw[i]; }
			bool operator==(Vec3f a) { return glm_vec3_eqv(raw, a.raw); }

			Vec3f operator +=(Vec3f a) {glm_vec3_add(raw, a.raw, raw); return *this; }
			Vec3f operator -=(Vec3f a) {glm_vec3_sub(raw, a.raw, raw); return *this; }
			Vec3f operator *=(Vec3f a) {glm_vec3_mul(raw, a.raw, raw); return *this; }
			Vec3f operator /=(Vec3f a) {glm_vec3_div(raw, a.raw, raw); return *this; }
		};
		typedef union Vec3i {
			ivec3 raw;
			struct {
				float x;
				float y;
				float z;
			};
			struct {
				float r;
				float g;
				float b;
			};
			int operator[](int i) const { return raw[i]; }
			int& const operator[](int i) { return raw[i]; }

			Vec3i operator +=(Vec3i a) { glm_ivec3_add(raw, a.raw, raw); return *this; }
			Vec3i operator -=(Vec3i a) { glm_ivec3_sub(raw, a.raw, raw); return *this; }
			Vec3i operator *=(Vec3i a) { glm_ivec3_mul(raw, a.raw, raw); return *this; }
		};
		
		/*****Vec4 Struct*******/
		typedef union Vec4f {
			vec4 raw;
			struct {
				float x;
				float y;
				float z;
				float w;
			};
			struct {
				float r;
				float g;
				float b;
				float a;
			};
			float operator[](int i) const { return raw[i]; }
			float& const operator[](int i) { return raw[i]; }
			bool operator==(Vec4f a) { return glm_vec3_eqv(raw, a.raw); }

			Vec4f operator +=(Vec4f a) { glm_vec4_add(raw, a.raw, raw); return *this; }
			Vec4f operator -=(Vec4f a) { glm_vec4_sub(raw, a.raw, raw); return *this; }
			Vec4f operator *=(Vec4f a) { glm_vec4_mul(raw, a.raw, raw); return *this; }
			Vec4f operator /=(Vec4f a) { glm_vec4_div(raw, a.raw, raw); return *this; }
		};
		typedef union Vec4i {
			ivec4 raw;
			struct {
				float x;
				float y;
				float z;
				float w;
			};
			struct {
				float r;
				float g;
				float b;
				float a;
			};
			int operator[](int i) const { return raw[i]; }
			int& const operator[](int i) { return raw[i]; }

			Vec4i operator +=(Vec3i a) { glm_ivec4_add(raw, a.raw, raw); return *this; }
			Vec4i operator -=(Vec3i a) { glm_ivec4_sub(raw, a.raw, raw); return *this; }
			Vec4i operator *=(Vec3i a) { glm_ivec4_mul(raw, a.raw, raw); return *this; }
		};

		typedef struct Mat4f {
			mat4 raw;// for now a wrapper
		};
	
	const struct Mat4f MAT4F_IDENTITY = { GLM_MAT4_IDENTITY_INIT };
	using RGBAf = Vec4f;
	using RGBAi = Vec4i;
	/************************************/
	/*	    VEC WRAPPER FUNCTIONS		*/
	/************************************/
		/*****Vec2 Functions*****/
		/*****Vec3 Functions*****/

		inline Vec3f operator+(Vec3f a, Vec3f b)
		{
			Vec3f d;
			glm_vec3_add(a.raw, b.raw, d.raw);
			return d;
		}

		inline Vec3f operator+(Vec3f a, f32 b)
		{
			Vec3f d;
			glm_vec3_adds(a.raw, b, d.raw);
			return d;
		}

		inline Vec3f operator-(Vec3f a, Vec3f b)
		{
			Vec3f d;
			glm_vec3_sub(a.raw, b.raw, d.raw);
			return d;
		}
		
		inline Vec3f operator-(Vec3f a, f32 b)
		{
			Vec3f d;
			glm_vec3_subs(a.raw, b, d.raw);
			return d;
		}

		inline Vec3f operator*(Vec3f a, Vec3f b)
		{
			Vec3f d;
			glm_vec3_mul(a.raw, b.raw, d.raw);
			return d;
		}

		inline Vec3f operator*(Vec3f a, f32 b)
		{
			Vec3f d;
			glm_vec3_scale(a.raw, b, d.raw);
			return d;
		}

		inline Vec3f operator/(Vec3f a, Vec3f b)
		{
			Vec3f d;
			glm_vec3_div(a.raw, b.raw, d.raw);
			return d;
		}

		inline Vec3f operator/(Vec3f a, f32 b)
		{
			Vec3f d;
			glm_vec3_divs(a.raw, b, d.raw);
			return d;
		}

		inline Vec3f normalise(Vec3f a)		{ glm_normalize(a.raw); }
		inline Vec3f dot(Vec3f a, Vec3f b)  { glm_dot(a.raw, b.raw); }
		inline Vec3f cross(Vec3f a, Vec3f b)
		{
			Vec3f d;
			glm_vec3_cross(a.raw, b.raw, d.raw);
			return d;
		}
		inline Vec3f cross_normalize(Vec3f a, Vec3f b)
		{
			Vec3f d{VEC3_ZERO};
			glm_vec3_crossn(a.raw, b.raw, d.raw);
			return d;
		}
	
		/*****vec4 Functions*****/
	}
}



#ifdef OLD_VEC
#define VEC3F_ZERO settlement::math::Vec3f{0.0f, 0.0f, 0.0f}

namespace settlement
{
	namespace math {
	/*****VEC TEMPLATE STRUCTS*****/
		template <typename T>
		struct Vec2 {
			T x, y;
		};

		template <typename T>
		struct Vec3 {
			T x, y, z;
		};

		template <typename T>
		struct Vec4 {
			T x, y, z, w;
		};
	/*****VEC2 UNSIGNED INT STRUCTS*****/
		using  Vec2u8	=	Vec2<u8>;
		using  Vec2u16	=	Vec2<u16>;
		using  Vec2u32	=	Vec2<u32>;
		using  Vec2u64	=	Vec2<u64>;
	/*****VEC2 SIGNED INT STRUCTS*****/
		using  Vec2i8	=	Vec2<s8>;
		using  Vec2i16	=	Vec2<s16>;
		using  Vec2i32	=	Vec2<s32>;
		using  Vec2i64	=	Vec2<s64>;
	/*****VEC2 FLOAT STRUCTS*****/
		using  Vec2f32	=	Vec2<f32>;
		using  Vec2f64	=	Vec2<f64>;
	/*****VEC2 TYPEDEF VARIANTS*****/
		using	Vec2i	=	Vec2i32;
		using	Vec2f	=	Vec2f32;
	/*****VEC3 UNSIGNED INT STRUCTS*****/
		using	Vec3u8	=	Vec3<u8>;
		using	Vec3u16	=	Vec3<u16>;
		using	Vec3u32	=	Vec3<u32>;
		using	Vec3u64	=	Vec3<u64>;
	/*****VEC3 SIGNED INT STRUCTS*****/
		using Vec3i8	=	Vec3<s8>;
		using Vec3i16	=	Vec3<s16>;
		using Vec3i32	=	Vec3<s32>;
		using Vec3i64	=	Vec3<s64>;
	/*****VEC3 FLOAT STRUCTS*****/
		using Vec3f32	=		Vec3<f32>;
		using Vec3f64	=	Vec3<f64>;
	/*****VEC3 TYPEDEF VARIANTS*****/
		using	Vec3i 	=	Vec3i32;
		using	Vec3f	=	Vec3f32;

		using	position=	Vec3f;
		using	rotation=	Vec3f;
		using	scale	=	Vec3f;

		using	RGBi 	=	Vec3u8;
		using	RGBf	=	Vec3f;

	/*****VEC4 UNSIGNED INT STRUCTS*****/
		using	Vec4u8	=	Vec4<u8>;
		using	Vec4u16	=	Vec4<u16>;
		using	Vec4u32	=	Vec4<u32>;
		using	Vec4u64	=	Vec4<u64>;
	/*****VEC4 SIGNED INT STRUCTS*****/
		using	Vec4i8	=	Vec4<s8>;
		using	Vec4i16	=	Vec4<s16>;
		using	Vec4i32	=	Vec4<s32>;
		using	Vec4i64	=	Vec4<s64>;
	/*****VEC4 FLOAT STRUCTS*****/
		using	Vec4f32	=	Vec4<f32>;
		using	Vec4f64	=	Vec4<f64>;
	/***VEC4 TYPEDEF VARIANTS*****/
		using	Vec4i	=	Vec4i32;
		using	Vec4f	=	Vec4f32;

		using RGBAi		=	Vec4u8;
		using RGBAf		=	Vec4f;
	/*****VEC2 FUNCTIONS*****/
		template <typename T, typename Y>
		inline Vec2<T> operator+(const Vec2<T>& a, const Vec2<Y>& b) { return Vec2<T>{ a.x + b.x, a.y + b.y }; }
		template <typename T, typename Y>
		inline Vec2<T> operator-(const Vec2<T>& a, const Vec2<Y>& b) { return Vec2<T>{ a.x - b.x, a.y - b.y }; }
		template <typename T, typename Y>
		inline Vec2<T> operator*(const Vec2<T>& a, const Vec2<Y>& b) { return Vec2<T>{ a.x* b.x, a.y* b.y }; }
		template <typename T, typename Y>
		inline Vec2<T> operator/(const Vec2<T>& a, const Vec2<Y>& b) { return Vec2<T>{ a.x / b.x, a.y / b.y }; }
		template <typename T, typename Y>
		inline Vec2<T> operator%(const Vec2<T>& a, const Vec2<Y>& b) { return Vec2<T>{ a.x% b.x, a.y% b.y }; }

		template <typename T, typename Y>
		inline Vec2<T> operator+(const Vec2<T>&a, const Y &b) { return Vec<T>{ a.x + b, a.y + b }; }
		template <typename T, typename Y>
		inline Vec2<T> operator-(const Vec2<T>&a, const Y &b) { return Vec<T>{ a.x - b, a.y - b }; }
		template <typename T, typename Y>
		inline Vec2<T> operator*(const Vec2<T>&a, const Y &b) { return Vec<T>{ a.x* b, a.y* b }; }
		template <typename T, typename Y>
		inline Vec2<T> operator/(const Vec2<T>&a, const Y &b) { return Vec<T>{ a.x / b, a.y / b }; }
		template <typename T, typename Y>
		inline Vec2<T> operator%(const Vec2<T>&a, const Y &b) { return Vec<T>{ a.x% b, a.y% b }; }

		template <typename T>
		inline Vec2<T> normalize(const Vec2<T>& a) { return a / sqrtf(a.x * a.x + a.y * a.y); }
		template <typename T>
		inline T dot(const Vec2<T>& a, const Vec2<T>& b) { return a.x * b.x + a.y * b.y; }
		template <typename T>
		inline T length(const Vec2<T>& a) { return sqrtf(a.x * a.x + a.y * a.y); }
		template <typename T, typename Y>
		inline T distance(const Vec2<T>& a, const Vec2<Y>& b) { return length(a - b); }
		template <typename T, typename Y>
		inline T angle(const Vec2<T>& a, const Vec2<Y>& b) { return acosf(dot(a, b) / (length(a) * length(b))); }

	/*****VEC3 FUNCTIONS*****/
		template <typename T>
		Vec3<T> Vec3Create(const T& a,const T& b,const T& c) { return Vec3<T>{ a, b, c }; }

		template <typename T, typename Y>
		inline Vec3<T> operator+(const Vec3<T>& a, const Vec3<Y>& b) { return Vec3<T>{ a.x + b.x, a.y + b.y, a.z + b.z }; }
		template <typename T, typename Y>
		inline Vec3<T> operator-(const Vec3<T>& a, const Vec3<Y>& b) { return Vec3<T>{ a.x - b.x, a.y - b.y, a.z - b.z }; }
		template <typename T, typename Y>
		inline Vec3<T> operator*(const Vec3<T>& a, const Vec3<Y>& b) { return Vec3<T>{ a.x* b.x, a.y* b.y, a.z* b.z }; }
		template <typename T, typename Y>
		inline Vec3<T> operator/(const Vec3<T>& a, const Vec3<Y>& b) { return Vec3<T>{ a.x / b.x, a.y / b.y, a.z / b.z }; }
		template <typename T, typename Y>
		inline Vec3<T> operator%(const Vec3<T>& a, const Vec3<Y>& b) { return Vec3<T>{ a.x% b.x, a.y% b.y, a.z% b.z }; }

		template <typename T, typename Y>
		inline Vec3<T> operator+(const Vec3<T>&a, const Y &b) { return Vec3<T>{ a.x + b, a.y + b, a.z + b }; }
		template <typename T, typename Y>
		inline Vec3<T> operator-(const Vec3<T>&a, const Y &b) { return Vec3<T>{ a.x - b, a.y - b, a.z - b }; }
		template <typename T, typename Y>
		inline Vec3<T> operator*(const Vec3<T>&a, const Y &b) { return Vec3<T>{ a.x* b, a.y* b, a.z* b }; }
		template <typename T, typename Y>
		inline Vec3<T> operator/(const Vec3<T>&a, const Y &b) { return Vec3<T>{ a.x / b, a.y / b, a.z / b }; }
		template <typename T, typename Y>
		inline Vec3<T> operator%(const Vec3<T>&a, const Y &b) { return Vec3<T>{ a.x% b, a.y% b, a.z% b }; }

		template <typename T>
		inline Vec3<T> normalize(const Vec3<T>& a) { return a / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
		template <typename T>
		inline Vec3<T> cross(const Vec3<T>& a, const Vec3<T>& b) { return Vec3<T>{ a.y* b.z - a.z * b.y, a.z* b.x - a.x * b.z, a.x* b.y - a.y * b.z }; }
		template <typename T, typename Y>
		inline T dot(const Vec3<T>& a, const Vec3<Y>& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }
		template <typename T>
		inline T length(const Vec3<T>& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z); }
		template <typename T, typename Y>
		inline T distance(const Vec3<T>& a, const Vec3<Y>& b) { return length(a - b); }
		template <typename T, typename Y>
		inline T angle(const Vec3<T>& a, const Vec3<Y>& b) { return acosf(dot(a, b) / (length(a) * length(b))); }

		template <typename T>
		inline Vec3<T> lerp(const Vec3<T>& a, const Vec3<T>& b, const int& start, const int& end,  const int& t) { return a + (b - a) * (t - start) / (end - start); }

	/*****VEC4 FUNCTIONS*****/
		template <typename T, typename Y>
		inline Vec4<T> operator+(const Vec4<T>& a, const Vec4<Y>& b) { return Vec4<T>{ a.x + b.x, a.y + b.y, a.z + b.z, a.w + b.w }; }
		template <typename T, typename Y>
		inline Vec4<T> operator-(const Vec4<T>& a, const Vec4<Y>& b) { return Vec4<T>{ a.x - b.x, a.y - b.y, a.z - b.z, a.w - b.w }; }
		template <typename T, typename Y>
		inline Vec4<T> operator*(const Vec4<T>& a, const Vec4<Y>& b) { return Vec4<T>{ a.x* b.x, a.y* b.y, a.z* b.z, a.w* b.w }; }
		template <typename T, typename Y>
		inline Vec4<T> operator/(const Vec4<T>& a, const Vec4<Y>& b) { return Vec4<T>{ a.x / b.x, a.y / b.y, a.z / b.z, a.w / b.w }; }
		template <typename T, typename Y>
		inline Vec4<T> operator%(const Vec4<T>& a, const Vec4<Y>& b) { return Vec4<T>{ a.x% b.x, a.y% b.y, a.z% b.z, a.w% b.w }; }

		template <typename T, typename Y>
		inline Vec4<T> operator+(const Vec4<T>&a, const Y &b) { return Vec<T>{ a.x + b, a.y + b, a.z + b, a.w + b }; }
		template <typename T, typename Y>
		inline Vec4<T> operator-(const Vec4<T>&a, const Y &b) { return Vec<T>{ a.x - b, a.y - b, a.z - b, a.w - b }; }
		template <typename T, typename Y>
		inline Vec4<T> operator*(const Vec4<T>&a, const Y &b) { return Vec<T>{ a.x* b, a.y* b, a.z* b, a.w* b }; }
		template <typename T, typename Y>
		inline Vec4<T> operator/(const Vec4<T>&a, const Y &b) { return Vec<T>{ a.x / b, a.y / b, a.z / b, a.w / b }; }
		template <typename T, typename Y>
		inline Vec4<T> operator%(const Vec4<T>&a, const Y &b) { return Vec<T>{ a.x% b, a.y% b, a.z% b, a.w% b }; }

		template <typename T>
		inline Vec4<T> normalize(const Vec4<T>& a) { return a / sqrtf(a.x * a.x + a.y * a.y + a.z * a.z + a.w * a.w); }
		template <typename T>
		inline Vec4<T> cross(const Vec4<T>& a, const Vec4<T>& b) { return Vec4<T>{ a.y* b.z - a.z * b.y, a.z* b.x - a.x * b.z, a.x* b.y - a.y * b.z, 0 }; }
		template <typename T, typename Y>
		inline T dot(const Vec4<T>& a, const Vec4<Y>& b) { return a.x * b.x + a.y * b.y + a.z * b.z + a.w * b.w; }
		template <typename T>
		inline T length(const Vec4<T>& a) { return sqrtf(a.x * a.x + a.y * a.y + a.z * a.z + a.w * a.w); }
		template <typename T, typename Y>
		inline T distance(const Vec4<T>& a, const Vec4<Y>& b) { return length(a - b); }
		template <typename T, typename Y>
		inline T angle(const Vec4<T>& a, const Vec4<Y>& b) { return acosf(dot(a, b) / (length(a) * length(b))); }

		template <typename T>
		inline Vec4<T> lerp(const Vec4<T>& a, const Vec4<T>& b, const int& start, const int& end, const int& t) { return a + (b - a) * (t - start) / (end - start); }
	}
}
#endif // OLD_VEC
#endif // !VEC_3_H
