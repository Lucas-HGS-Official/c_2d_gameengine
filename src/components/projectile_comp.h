#pragma once

#include <stdint.h>
#include "stdbool.h"


typedef struct Projectile_Comp_t {
    int damage;
    int16_t emitting_entt_id;
    float duration_timer;
    bool is_friendly;
} Projectile_Comp_t;
