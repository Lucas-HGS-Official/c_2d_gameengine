#pragma once

#include <raylib.h>

#include "ECS.h"
#include "assets_manager.h"


System_t init_render_system(void);
void render_system_update(System_t *render_system, Camera2D *camera,  World_t *world, AssetsManager_t *assets_manager);
