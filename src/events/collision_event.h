#pragma once

#include <stdarg.h>
#include <stdint.h>

#include "ECS.h"


typedef struct Collision_Event_t {
    Entity_t a;
    Entity_t b;
} Collision_Event_t;
