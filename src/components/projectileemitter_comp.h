#pragma once

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>


typedef struct ProjectileEmitter_comp_t {
    Vector2 velocity;
    float duration;
    float timer;
    int frequency;
    int damage;
    int16_t emitting_entt_id;
    bool is_friendly;
} ProjectileEmitter_comp_t;
