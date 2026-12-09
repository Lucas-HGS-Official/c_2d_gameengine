#include "rendercollider_system.h"

#include <raylib.h>
#include <stdbool.h>
#include <stdint.h>

#include "log_dot_c/log.h"

#include "ECS.h"
#include "game.h"
#include "base_system.h"
#include "transform_comp.h"
#include "boxcollider_comp.h"


System_t init_rendercollider_system(void) {
    System_t new_rendercollider_system = init_system(2, TRANSFORM_COMP, BOXCOLLIDER_COMP);
    log_info("render collider system initialized");

    return new_rendercollider_system;
}
void rendercollider_system_update(System_t *rendercollider_system, Camera2D *camera,  World_t *world, bool is_debugging) {
    if (!is_debugging) {
        return;
    }
    int16_t n_entitites = rendercollider_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = rendercollider_system->entities.id_list[i];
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

        BeginMode2D(*camera);
        DrawRectangleLinesEx(collision_box_entt, 1.f, YELLOW);
        EndMode2D();
    }
}
