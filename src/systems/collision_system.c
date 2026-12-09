#include "collision_system.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "collision_event.h"

#include "ECS.h"
#include "event_bus.h"
#include "log_dot_c/log.h"
#include "game.h"

#include "transform_comp.h"
#include "boxcollider_comp.h"

#include "base_system.h"


System_t init_collision_system(void) {
    System_t new_collision_system = init_system(2, TRANSFORM_COMP, BOXCOLLIDER_COMP);
    log_info("collision system initialized");

    return new_collision_system;
}
void collision_system_update(System_t *collision_system, Game_t *game, World_t *world) {
    int16_t n_entitites = collision_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = collision_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Transform_Comp_t *transform_entt = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);
        BoxCollider_Comp_t *boxcollider_entt = world_get_component_of_entity(world, entt_id, BOXCOLLIDER_COMP);

        Rectangle collision_box_entt = {
            .width=boxcollider_entt->width,
            .height=boxcollider_entt->height,
            .x=boxcollider_entt->x + transform_entt->position.x,
            .y=boxcollider_entt->y + transform_entt->position.y,
        };

        bool is_colliding = false;

        int16_t collided_entt = entt_id;

        for (int16_t j=i; j<n_entitites; j++) {
            int16_t entt_collision_check_id = collision_system->entities.id_list[j];
            if (entt_collision_check_id < 0) {
                continue;
            }
            if (entt_id == entt_collision_check_id) {
                continue;
            }

            Transform_Comp_t *transform_collided_entt = world_get_component_of_entity(world, entt_collision_check_id, TRANSFORM_COMP);
            BoxCollider_Comp_t *boxcollider_collided_entt = world_get_component_of_entity(world, entt_collision_check_id, BOXCOLLIDER_COMP);

            Rectangle collided_box_entt = {
                .width=boxcollider_collided_entt->width,
                .height=boxcollider_collided_entt->height,
                .x=boxcollider_collided_entt->x + transform_collided_entt->position.x,
                .y=boxcollider_collided_entt->y + transform_collided_entt->position.y,
            };

            is_colliding = CheckCollisionRecs(collision_box_entt, collided_box_entt);
            if (is_colliding) {
                collided_entt = entt_collision_check_id;

                Collision_Event_t collision_event = {
                    .a=entt_id,
                    .b=collided_entt,
                };

                emit_event(world, game->event_bus, COLLISION_EVENT, &collision_event);
            }
        }
    }
}
