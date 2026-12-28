#pragma once

#include <raylib.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"

#include "projectile_comp.h"


static void _projectile_life_on_update(World_t *world, Entity_t id);


void projectile_life_system_update(System_t *projectile_life_system, World_t *world, float dt) {
    int n_entitites = projectile_life_system->entities.length;
    for (int i=0; i<n_entitites; i++) {
        Entity_t id = projectile_life_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, projectile_life_system, id, comps);

        Projectile_Comp_t *projetile = comps[PROJECTILE_COMP];
        if (projetile->duration_timer <= 0) {
            _projectile_life_on_update(world, id);
        } else {
            projetile->duration_timer -= dt;
        }

    }

    return;
}


static void _projectile_life_on_update(World_t *world, Entity_t id) {
    world_kill_entity(world, id);

    return;
}
