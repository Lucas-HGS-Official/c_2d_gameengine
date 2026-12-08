#include "camera_system.h"

#include <raylib.h>
#include <raymath.h>
#include <stdbool.h>
#include <stdint.h>

#include "ECS.h"
#include "log_dot_c/log.h"
#include "game.h"

#include "camera_comp.h"

#include "base_system.h"
#include "transform_comp.h"


System_t init_camera_system(void) {
    int comp_arr[2]={CAMERA_COMP, TRANSFORM_COMP};
    System_t new_camera_system = init_system(comp_arr, 2);
    log_info("collision system initialized");

    return new_camera_system;
}
void camera_system_update(System_t *camera_system, World_t *world) {
    int16_t n_entitites = camera_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = camera_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Camera_Comp_t *camera_entt = SYSTEM_GET_COMP(world, CAMERA_COMP, entt_id);
        Transform_Comp_t *transform_entt = SYSTEM_GET_COMP(world, TRANSFORM_COMP, entt_id);

        Vector2 *cam_target = &camera_entt->cam->target;

        *cam_target = transform_entt->position;
        cam_target->x=Clamp(cam_target->x, camera_entt->min.x, camera_entt->max.x);
        cam_target->y=Clamp(cam_target->y, camera_entt->min.y, camera_entt->max.y);
    }
}
