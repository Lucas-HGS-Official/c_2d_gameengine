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
    int n_entitites = camera_system->entities.length;
    for (int i=0; i<n_entitites; i++) {
        Entity_t id = camera_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, camera_system, id, comps);

        Camera_Comp_t *camera = comps[CAMERA_COMP];
        Transform_Comp_t *transform = comps[TRANSFORM_COMP];

        Vector2 *cam_target = &camera->cam->target;

        *cam_target = transform->position;
        cam_target->x=Clamp(cam_target->x, camera->min.x, camera->max.x);
        cam_target->y=Clamp(cam_target->y, camera->min.y, camera->max.y);
    }
}
