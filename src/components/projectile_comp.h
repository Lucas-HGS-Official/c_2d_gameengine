#pragma once

#include <stdint.h>
#include <stdbool.h>

#include "ECS.h"


typedef struct Projectile_Comp_t {
    int damage;
    entity_t emitting_entt_id;
    float duration_timer;
    bool is_friendly;
} Projectile_Comp_t;
