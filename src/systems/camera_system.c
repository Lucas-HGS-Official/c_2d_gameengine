#pragma once

#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"

#include "camera_comp.h"

#include "transform_comp.h"


void camera_system_update(System_t *camera_system, World_t *world) {
    int16_t n_entitites = camera_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = camera_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Camera_Comp_t *camera = world_get_component_of_entity(world, entt_id, CAMERA_COMP);
        Transform_Comp_t *transform = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);

        Vector2 *cam_target = &camera->cam->target;

        *cam_target = transform->position;
        cam_target->x=Clamp(cam_target->x, camera->min.x, camera->max.x);
        cam_target->y=Clamp(cam_target->y, camera->min.y, camera->max.y);
    }
}
