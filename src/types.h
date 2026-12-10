
#pragma once

#include <float.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef size_t usize;

//
// NOTE: Helper macros
//

#define UNUSED(x)              (void)(x);
#define ARRAY_COUNT(x)         (sizeof((x)) / sizeof((x)[0]))
#define MAX(a, b)              ((a) > (b) ? (a) : (b))
#define MIN(a, b)              ((a) < (b) ? (a) : (b))
#define CLAMP(n, lower, upper) (MAX(MIN(n, upper), lower))
#define ABS(x)                 ((x) < 0.0f ? -(x) : (x))
#define SIGN(x)                ((x) < 0.0f ? -1.0 : 1.0)
#define KILOBYTES(x)           ((x) * 1024)
#define MEGABYTES(x)           ((KILOBYTES(x)) * 1024)

#define IS_BIT_SET(byte, bit) ((((byte) & (1u << (bit))) != 0u))

#define FOURCC_BE(a, b, c, d) (((u32)(a) << 24) | ((u32)(b) << 16) | ((u32)(c) << 8) | (u32)(d))
#define FOURCC_LE(a, b, c, d) ((u32)(a) | ((u32)(b) << 8) | ((u32)(c) << 16) | ((u32)(d) << 24))

