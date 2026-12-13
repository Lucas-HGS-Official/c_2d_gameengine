#pragma once

#include <stdarg.h>
#include <stdint.h>

#include "ECS.h"


typedef struct Collision_Event_t {
    entity_t a;
    entity_t b;
} Collision_Event_t;
