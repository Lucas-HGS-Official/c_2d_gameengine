#include "movement_system.h"

#include <stdint.h>

#include "log_dot_c/log.h"

#include "ECS.h"
#include "game.h"
#include "base_system.h"
#include "rigidbody_comp.h"
#include "transform_comp.h"


System_t init_movement_system() {
    System_t new_movement_system = init_system(2, TRANSFORM_COMP, RIGIDBODY_COMP);
    log_info("movement system initialized");

    return new_movement_system;
}
void movement_system_update(System_t *movement_system, World_t *world, float dt) {
    for (int16_t i=0; i<movement_system->entities.length; i++) {
        int16_t entt_id = movement_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Transform_Comp_t *transform_entt = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);
        RigidBody_Comp_t *rigidbody_entt = world_get_component_of_entity(world, entt_id, RIGIDBODY_COMP);

        transform_entt->position.x += rigidbody_entt->velocity.x * dt;
        transform_entt->position.y += rigidbody_entt->velocity.y * dt;
    }

    return;
}
