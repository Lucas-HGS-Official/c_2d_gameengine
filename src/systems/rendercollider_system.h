#pragma once

#include <raylib.h>

#include "ECS.h"


System_t init_rendercollider_system(void);
void rendercollider_system_update(System_t *rendercollider_system, Camera2D *camera,  World_t *world, bool is_debugging);
