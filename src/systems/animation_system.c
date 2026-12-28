#pragma once

#include <stdint.h>

#include "animation_comp.h"

#include "ECS.h"
#include "game.h"
#include "sprite_comp.h"
#include "animation_comp.h"


void animation_system_update(System_t *animation_system, World_t *world, float dt) {
    for (int i=0; i<animation_system->entities.length; i++) {
        Entity_t id = animation_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }
        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, animation_system, id, comps);

        Sprite_Comp_t *sprite_entt = comps[SPRITE_COMP];
        Animation_Comp_t *animation = comps[ANIMATION_COMP];

        if (animation->current_frame >= animation->num_frames) {
            animation->current_frame = 0;
        }
        if (animation->timer < 0.f) {
            animation->timer = animation->frame_time;
            animation->current_frame++;
        }
        animation->timer -= dt;

        sprite_entt->rec.x = sprite_entt->rec.width * animation->current_frame;
    }
}
