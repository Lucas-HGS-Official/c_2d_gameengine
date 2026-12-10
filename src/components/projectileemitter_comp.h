#pragma once

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>


typedef struct ProjectileEmitter_comp_t {
    Vector2 velocity;
    float on_screen_duration;
    float emitting_timer;
    float emitting_frequency;
    int damage;
    int16_t emitting_entt_id;
    bool is_friendly;
} ProjectileEmitter_comp_t;
