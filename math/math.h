#pragma once

#include "rng.h"

#ifdef __cplusplus
extern "C" {
#endif

#ifndef INFINITY
#define INFINITY __builtin_inff()
#endif

static inline uint64_t next_pow2_u64(uint64_t x) {
    if (x <= 1) return 1;
    if (x > (1ULL << 63)) return 0;
    x--;
    x |= x >> 1;
    x |= x >> 2;
    x |= x >> 4;
    x |= x >> 8;
    x |= x >> 16;
    x |= x >> 32;
    return x + 1;
}

#ifndef EPSILON
#define EPSILON 1e-5
#endif

#ifndef M_PI
#define M_PI 3.141592653589793238462643383279502884
#endif

static inline i64 powi(i64 n, i64 e){
    if (e == 1) return n;
    if (e == 2) return n * n;
    i64 acc = n;
    for (i64 i = 1; i < e; i++)
        acc *= n;
    return acc;
}

static __attribute__((always_inline)) inline float sqrtf(float v){
#if defined(__aarch64__) && !defined(__APPLE__)
    //TODO: AARCH64 does not seem to provide a sine function, we need an aprox
    return 0;
#else 
    return __builtin_sqrtf(v);
#endif
}

static inline double pow2(double v){
    return v*v;
}

static __attribute__((always_inline)) inline float powf(float a, float b){
    return __builtin_powf(a,b);
}

static __attribute__((always_inline)) inline float sinf(float a){
#if defined(__aarch64__) && !defined(__APPLE__)
    return 0;//__builtin_sin(a);
#else 
    return __builtin_sinf(a);
#endif
}

static inline double pow3(double v){
    return v*v*v;
}

static inline int min(int a, int b){
    return a < b ? a : b;
}

static inline float minf(float a, float b){
    return a < b ? a : b;
}

static inline int max(int a, int b){
    return a > b ? a : b;
}

static inline float maxf(float a, float b){
    return a > b ? a : b;
}

static inline int abs(int n){
    return n < 0 ? -n : n;
}

static inline int clamp(int v, int min, int max){
    int t = v < min ? min : v;
    return t > max ? max : t;
}

static inline float absf(float n){
    return n < 0 ? -n : n;
}

static inline double absd(double n){
    return n < 0 ? -n : n;
}

static inline float clampf(float v, float min, float max){
    float t = v < min ? min : v;
    return t > max ? max : t;
}

static inline float saturate(float v){
    return clampf(v, 0, 1.f);
}

static inline int sign(int x) {
    return x < 0 ? -1 : 1;
}

static inline int signf(float x) {
    return x < 0 ? -1 : 1;
}

static inline int lerp(int i, int start, int end, int steps) {
    return start + (end - start) * i / steps;
}

static inline bool float_zero(float a){
    const float epsilon = 1e-6f;
    return absf(a) < epsilon;
}

static inline float lerpf(float a, float b, float t) {
  if((a<=0 && b>=0) || (a>=0 && b<=0)) return t*b + (1-t)*a;

  if(t==1) return b;
  
  const float x = a + t*(b-a);
  return (t>1) == (b>a) ? maxf(b,x) : minf(b,x);
}

static inline i64 ceil_to_int(double val){
    i64 whole = (i64)val;
    double frac = val - (double)whole;

    return frac > 0 ? whole + 1 : whole;
}

static inline double ceil(double val){
    return (double)ceil_to_int(val);
}

static inline i64 round_to_int(double val){
    i64 whole = (i64)val;
    double frac = val - (double)whole;
    
    if (frac <= -0.5) return whole - 1;
    return frac >= 0.5 ? whole + 1 : whole;
}

static inline i64 floor_to_int(double val){
    return (i64)val;
}

static inline double floor(double val){
    return (double)floor_to_int(val);
}

static inline int64_t abs_i64(int64_t v){
    return v < 0 ? -v : v;
}

static inline int64_t clamp_i64(int64_t v, int64_t lo, int64_t hi){
    if (v < lo) return lo;
    if (v > hi) return hi;
    return v;
}

static uint64_t sqrt_u64(uint64_t x){
    uint64_t op = x;
    uint64_t res = 0;
    uint64_t one = 1ULL << 62;
    while (one > op) one >>= 2;
    while (one != 0) {
        if (op >= res + one) {
            op -= res + one;
            res = (res >> 1) + one;
        } else {
            res >>= 1;
        }
        one >>= 2;
    }
    return res;
}

#ifdef __cplusplus
}
#endif