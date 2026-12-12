#pragma once

#include <raylib.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"

#include "projectile_comp.h"


static void _projectile_life_on_update(World_t *world, Projectile_Comp_t projetile, int16_t entt_id);


void projectile_life_system_update(System_t *projectile_life_system, World_t *world, float dt) {
    int16_t n_entitites = projectile_life_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = projectile_life_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Projectile_Comp_t *projetile = world_get_component_of_entity(world, entt_id, PROJECTILE_COMP);
        if (projetile->duration_timer <= 0) {
            _projectile_life_on_update(world, *projetile, entt_id);
        } else {
            projetile->duration_timer -= dt;
        }

    }

    return;
}


static void _projectile_life_on_update(World_t *world, Projectile_Comp_t projetile, int16_t entt_id) {
    world_kill_entity(world, entt_id);

    return;
}
