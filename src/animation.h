// animation.h
#ifndef ANIMATION_H
#define ANIMATION_H

#include "raylib.h"
#include <stdbool.h>
#include<math.h>

typedef struct {
    Vector2 start;
    Vector2 target;
    Vector2 current;
    float duration;    // total time in seconds
    float elapsed;     // time passed
    bool active;
} MoveAnimation;

static inline void StartMoveAnimation(MoveAnimation *anim, Vector2 start, Vector2 target, float duration) {
    if (anim->active) return;
    anim->start = start;
    anim->target = target;
    anim->current = start;
    anim->duration = duration;
    anim->elapsed = 0.0f;
    anim->active = true;
}

static inline float EaseInOutCubic(float t) {
    if (t < 0.5f) {
        return 4.0f * t * t * t; // accelerate
    } else {
        float f = (t - 1.0f);
        return 1.0f + 4.0f * f * f * f; // decelerate
    }
}

static inline float easeOutCubic(float t) {
    return 1 - pow(1-t, 3);
}

static inline void UpdateMoveAnimation(MoveAnimation *anim, float dt) {
    if (!anim->active) return;
    DEBUG("UpdateMoveAnimation");
    TraceLog(LOG_INFO, "anim.active=%d", anim->active);
    TraceLog(LOG_INFO, "anim.start=(%f, %f)", anim->start.x, anim->start.y);
    TraceLog(LOG_INFO, "anim.current=(%f, %f)", anim->current.x, anim->current.y);
    TraceLog(LOG_INFO, "anim.target=(%f, %f)", anim->target.x, anim->target.y);

    anim->elapsed += dt;
    float t = anim->elapsed / anim->duration;
    if (t >= 1.0f) {
        anim->current = anim->target;
        anim->active = false;
    } else {
        float eased = EaseInOutCubic(t);
        anim->current.x = anim->start.x + (anim->target.x - anim->start.x) * eased;
        anim->current.y = anim->start.y + (anim->target.y - anim->start.y) * eased;
    }
}

#endif
