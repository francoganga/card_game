#ifndef VEC2_H
#define VEC2_H

#include <stdio.h>
#include <math.h>

typedef struct {
    float x;
    float y;
} Vec2;

/* Constructors */
static inline Vec2 vec2(float x, float y) {
    Vec2 result = { x, y };
    return result;
}

/* Utilities */
static inline void vec2_print(Vec2 a) {
    printf("Vec2(%.3f, %.3f)\n", a.x, a.y);
}

/* Basic operations */
static inline Vec2 vec2_add(Vec2 a, Vec2 b) {
    return vec2(a.x + b.x, a.y + b.y);
}

static inline Vec2 vec2_sub(Vec2 a, Vec2 b) {
    return vec2(a.x - b.x, a.y - b.y);
}

static inline Vec2 vec2_scale(Vec2 a, float s) {
    return vec2(a.x * s, a.y * s);
}

static inline float vec2_dot(Vec2 a, Vec2 b) {
    return a.x * b.x + a.y * b.y;
}

static inline float vec2_length_sq(Vec2 a) {
    return vec2_dot(a, a);
}

static inline float vec2_length(Vec2 a) {
    return sqrtf(vec2_length_sq(a));
}

static inline Vec2 vec2_normalize(Vec2 a) {
    float len = vec2_length(a);
    if (len > 0.0f) {
        return vec2(a.x / len, a.y / len);
    }
    return vec2(0.0f, 0.0f);
}

/* Convert to array (if you need it) */
static inline void vec2_to_array(Vec2 a, float out[2]) {
    out[0] = a.x;
    out[1] = a.y;
}

#endif /* VEC2_H */
