#pragma once

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "transform_comp.h"
#include "boxcollider_comp.h"


void rendercollider_system_update(System_t *rendercollider_system, Camera2D *camera,  World_t *world, bool is_debugging) {
    if (!is_debugging) {
        return;
    }
    int n_entitites = rendercollider_system->entities.length;
    for (int i=0; i<n_entitites; i++) {
        Entity_t id = rendercollider_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, rendercollider_system, id, comps);

        Transform_Comp_t *transform = comps[TRANSFORM_COMP];
        BoxCollider_Comp_t *boxcollider = comps[BOXCOLLIDER_COMP];

        Rectangle collision_box_entt = {
            .width=boxcollider->width,
            .height=boxcollider->height,
            .x=boxcollider->x + transform->position.x,
            .y=boxcollider->y + transform->position.y,
        };

        BeginMode2D(*camera);
        DrawRectangleLinesEx(collision_box_entt, 1.f, YELLOW);
        EndMode2D();
    }
}
