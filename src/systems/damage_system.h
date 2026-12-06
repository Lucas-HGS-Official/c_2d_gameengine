#pragma once

#include "ECS.h"
#include "../game/game.h"


System_t init_damage_system(void);
void damage_system_subscribe_to_events(EventBus_t *event_bus);
void damage_system_update(System_t *damage_system, Game_t *game, World_t *world);
