#pragma once

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "rigidbody_comp.h"
#include "transform_comp.h"


void movement_system_update(System_t *movement_system, World_t *world, float dt) {
    for (int i=0; i<movement_system->entities.length; i++) {
        Entity_t id = movement_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, movement_system, id, comps);

        Transform_Comp_t *transform = comps[TRANSFORM_COMP];
        RigidBody_Comp_t *rigidbody = comps[RIGIDBODY_COMP];

        transform->position.x += rigidbody->velocity.x * dt;
        transform->position.y += rigidbody->velocity.y * dt;
    }

    return;
}
