#ifndef CORE_TYPES_H
#define CORE_TYPES_H

#include <cstdint>

//Unsigned integer types
typedef std::uint8_t u8;
typedef std::uint16_t u16;
typedef std::uint32_t u32;
typedef std::uint64_t u64;

//Signed integer types
typedef std::int8_t s8;
typedef std::int16_t s16;
typedef std::int32_t s32;
typedef std::int64_t s64;

//Floating point types
typedef float f32;
typedef double f64;

//Character types
typedef unsigned char uchar;
typedef char c8;
typedef wchar_t c16;

//String types
typedef const char* cstring;

#endif // !CORE_TYPES_H
