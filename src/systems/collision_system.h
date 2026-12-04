#pragma once

#include "ECS.h"
#include "../game/game.h"


System_t init_collision_system(void);
void collision_system_update(System_t *collision_system, Game_t *game, World_t *world);
