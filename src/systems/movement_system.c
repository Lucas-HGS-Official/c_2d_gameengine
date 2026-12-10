#pragma once

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "rigidbody_comp.h"
#include "transform_comp.h"


void movement_system_update(System_t *movement_system, World_t *world, float dt) {
    for (int16_t i=0; i<movement_system->entities.length; i++) {
        int16_t entt_id = movement_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Transform_Comp_t *transform = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);
        RigidBody_Comp_t *rigidbody = world_get_component_of_entity(world, entt_id, RIGIDBODY_COMP);

        transform->position.x += rigidbody->velocity.x * dt;
        transform->position.y += rigidbody->velocity.y * dt;
    }

    return;
}
