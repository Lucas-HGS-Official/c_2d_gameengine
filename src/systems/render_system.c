#pragma once

#include <stdint.h>
#include <stdlib.h>

#include <raylib.h>
#include "darray/darray.h"

#include "ECS.h"
#include "game.h"
#include "assets_manager.h"
#include "transform_comp.h"
#include "sprite_comp.h"


typedef struct Renderable_Entity {
    Transform_Comp_t *transform;
    Sprite_Comp_t *sprite;
} Renderable_Entity;


static int _comp_z_index(const void * elem1, const void * elem2);


void render_system_update(System_t *render_system, Camera2D *camera,  World_t *world, AssetsManager_t *assets_manager) {
    Transform_Comp_t *transform = nullptr;
    Sprite_Comp_t *sprite_entt = nullptr;

    Renderable_Entity *render_entt_darr = nullptr;

    for (int i=0; i<render_system->entities.length; i++) {
        Entity_t id = render_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, render_system, id, comps);

        transform = comps[TRANSFORM_COMP];
        sprite_entt = comps[SPRITE_COMP];

        Renderable_Entity new_render_entt = {
            .transform=transform,
            .sprite=sprite_entt,
        };

        darray_push(render_entt_darr, new_render_entt);
    }

    qsort(render_entt_darr, darray_size(render_entt_darr), sizeof(Renderable_Entity), _comp_z_index);

    for (int i=0; i<darray_size(render_entt_darr); i++) {
        sprite_entt = render_entt_darr[i].sprite;
        transform = render_entt_darr[i].transform;

        Texture2D entt_texture = assets_manager->textures_arr[sprite_entt->texture_id];
        Rectangle entt_dest_rec = {
            .x=transform->position.x,
            .y=transform->position.y,
            .width=sprite_entt->rec.width * transform->scale,
            .height=sprite_entt->rec.height * transform->scale,
        };
        Rectangle entt_src_rec = sprite_entt->rec;

        if (!sprite_entt->is_fixed) {
            BeginMode2D(*camera);

            DrawTexturePro(entt_texture, entt_src_rec, entt_dest_rec, sprite_entt->origin, transform->rotation, sprite_entt->color);

            EndMode2D();
        } else {
            DrawTexturePro(entt_texture, entt_src_rec, entt_dest_rec, sprite_entt->origin, transform->rotation, sprite_entt->color);
        }
    }
    darray_free(render_entt_darr);

    return;
}


static int _comp_z_index(const void * elem1, const void * elem2)  {
   if (((Renderable_Entity*)elem1)->sprite == nullptr || ((Renderable_Entity*)elem2)->sprite == nullptr) {
       return 0;
   }

   uint32_t f = ((Renderable_Entity*)elem1)->sprite->z_index;
   uint32_t s = ((Renderable_Entity*)elem2)->sprite->z_index;

   if (f > s) return  1;
   if (f < s) return -1;
   return 0;
}
