#pragma once

#ifndef asm
#define asm __asm__
#endif

#ifdef __cplusplus
extern "C" {
#endif

#define offsetof(type, member) __builtin_offsetof(type, member)
 
#define bswap16(v) __builtin_bswap16((uint16_t)(v))
#define bswap32(v) __builtin_bswap32((uint32_t)(v))
#define bswap64(v) __builtin_bswap64((uint64_t)(v))
#define bswap128(v) ((((uint128_t)bswap64((uint64_t)(v))) << 64) | (uint128_t)bswap64((uint64_t)((uint128_t)(v) >> 64)))

#if __BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__
  #define be16(v) bswap16(v)
  #define be32(v) bswap32(v)
  #define be64(v) bswap64(v)
#else
  #define be16(v) ((uint16_t)(v))
  #define be32(v) ((uint32_t)(v))
  #define be64(v) ((uint64_t)(v))
#endif

#define rd_be16(p) ( ((uint16_t)((const uint8_t*)(p))[0] << 8)  | \
                     ((uint16_t)((const uint8_t*)(p))[1]) )

#define rd_be32(p) ( ((uint32_t)((const uint8_t*)(p))[0] << 24) | \
                     ((uint32_t)((const uint8_t*)(p))[1] << 16) | \
                     ((uint32_t)((const uint8_t*)(p))[2] << 8)  | \
                     ((uint32_t)((const uint8_t*)(p))[3]) )

#define wr_be16(p, v) do { \
    (p)[0] = (uint8_t)((v) >> 8); \
    (p)[1] = (uint8_t)(v); \
} while(0)

#define wr_be32(p, v) do { \
    (p)[0] = (uint8_t)((v) >> 24); \
    (p)[1] = (uint8_t)((v) >> 16); \
    (p)[2] = (uint8_t)((v) >> 8);  \
    (p)[3] = (uint8_t)(v); \
} while(0)

typedef unsigned int uint32_t;
typedef signed __int128 int128_t;
typedef unsigned __int128 uint128_t;
#ifndef CROSS
typedef unsigned long int size_t;
typedef unsigned long long uint64_t;
typedef unsigned long long uintptr_t;

#define UINT64_MAX 0xFFFFFFFFFFFFFFFFULL
#define UINT16_MAX 0xFFFF
#define UINT32_MAX 0xFFFFFFFF
#define UINT8_MAX 0xFF

typedef unsigned short uint16_t;
typedef unsigned char uint8_t;

typedef signed int int32_t;
typedef long long int64_t;
typedef long long intptr_t;
typedef signed short int16_t;
typedef signed char int8_t;

#define INT64_MAX 0x7FFFFFFFFFFFFFFFULL
#define INT32_MAX 0x7FFFFFFF
#define INT16_MAX 0x7FFF
#define INT8_MAX 0x7F

#define NULL 0

#ifndef __cplusplus
typedef unsigned char bool;

#define true 1
#define false 0
#endif

#else

#include <stdint.h>
#include <stddef.h>
#include <stdbool.h>

#endif

#define FLOAT_MAX 3.40282347e+38F

#define N_ARR(arr) (sizeof(arr)/sizeof((arr)[0]))

#define ALIGN_DOWN(value, align) ((value) & ~((__typeof__((value) + (align)))((align) - 1)))
#define ALIGN_UP(value, align) ALIGN_DOWN((value) + ((align) - 1), align)

typedef struct sizedptr {
    uintptr_t ptr;
    size_t size;
} sizedptr;

#ifdef __cplusplus
}
#endif

typedef signed char tern;

typedef uint32_t u32;
typedef uint64_t u64;
typedef int128_t i128;
typedef uint128_t u128;
typedef uint16_t u16;
typedef uint8_t u8;
typedef uintptr_t uptr;

typedef uint64_t paddr_t;
typedef uint64_t uaddr_t;
typedef uint64_t kaddr_t;

typedef char* literal;
typedef char** strarr;
typedef size_t usize;

typedef int32_t i32;
typedef int64_t i64;
typedef int16_t i16;
typedef int8_t i8;

typedef struct {
    uptr start;
    i64 size;
} range_t;