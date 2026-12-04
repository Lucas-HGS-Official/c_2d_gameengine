#pragma once

#include <stdarg.h>
#include <stdint.h>

#include "ECS.h"


typedef struct Collision_Event_t {
    int16_t a;
    int16_t b;
} Collision_Event_t;


void collision_event_callback(World_t *world, void *collision_event);
