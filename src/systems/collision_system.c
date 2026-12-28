#pragma once

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "collision_event.h"

#include "ECS.h"
#include "event_bus.h"
#include "game.h"

#include "transform_comp.h"
#include "boxcollider_comp.h"


void collision_system_update(System_t *collision_system, Game_t *game, World_t *world) {
    int n_entitites = collision_system->entities.length;
    for (int i=0; i<n_entitites; i++) {
        Entity_t id = collision_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }
        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, collision_system, id, comps);

        // Transform_Comp_t *transform = world_get_component_of_entity(world, id, TRANSFORM_COMP);
        // BoxCollider_Comp_t *boxcollider = world_get_component_of_entity(world, id, BOXCOLLIDER_COMP);
        Transform_Comp_t *transform = comps[TRANSFORM_COMP];
        BoxCollider_Comp_t *boxcollider = comps[BOXCOLLIDER_COMP];

        Rectangle collision_box_entt = {
            .width=boxcollider->width,
            .height=boxcollider->height,
            .x=boxcollider->x + transform->position.x,
            .y=boxcollider->y + transform->position.y,
        };

        bool is_colliding = false;

        Entity_t collided_entt = id;

        for (int16_t j=i; j<n_entitites; j++) {
            Entity_t entt_collision_check_id = collision_system->entities.id_list[j];
            if (entt_collision_check_id < 0) {
                continue;
            }
            if (id == entt_collision_check_id) {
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
                    .a=id,
                    .b=collided_entt,
                };

                emit_event(world, game->event_bus, COLLISION_EVENT, &collision_event);
            }
        }
    }
}
