#pragma once

#include <stdint.h>

#include "animation_comp.h"

#include "ECS.h"
#include "game.h"
#include "sprite_comp.h"
#include "animation_comp.h"


void animation_system_update(System_t *animation_system, World_t *world, float dt) {
    for (int16_t i=0; i<animation_system->entities.length; i++) {
        int16_t entt_id = animation_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        Sprite_Comp_t *sprite_entt = world_get_component_of_entity(world, entt_id, SPRITE_COMP);
        Animation_Comp_t *animation = world_get_component_of_entity(world, entt_id, ANIMATION_COMP);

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
