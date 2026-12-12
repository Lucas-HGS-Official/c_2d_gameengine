#pragma once

#include <raylib.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"

#include "boxcollider_comp.h"
#include "projectile_comp.h"
#include "projectileemitter_comp.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"
#include "transform_comp.h"


static void _emit_projectile_on_update(World_t *world, Transform_Comp_t transform, ProjectileEmitter_comp_t emitter, int16_t entt_id);


void emit_projectile_system_update(System_t *emit_projectile_system, World_t *world, float dt) {
    int16_t n_entitites = emit_projectile_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = emit_projectile_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        ProjectileEmitter_comp_t *project_emitter = world_get_component_of_entity(world, entt_id, PROJECTILEEMITTER_COMP);
        Transform_Comp_t *transform = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);

        if (project_emitter->emitting_timer <= 0) {
            project_emitter->emitting_timer = project_emitter->emitting_frequency;
            _emit_projectile_on_update(world, *transform, *project_emitter, entt_id);
        } else {
            project_emitter->emitting_timer -= dt;
        }
    }

    return;
}


static void _emit_projectile_on_update(World_t *world, Transform_Comp_t transform, ProjectileEmitter_comp_t emitter, int16_t entt_id) {
    int16_t projectile = world_create_entity(world);

    if (world_entity_has_component(world, entt_id, SPRITE_COMP)) {
        Sprite_Comp_t *sprite_p = world_get_component_of_entity(world, entt_id, SPRITE_COMP);
        Rectangle sprite_rec = sprite_p->rec;

        transform.position.x += (transform.scale * sprite_rec.width)/2;
        transform.position.y += (transform.scale * sprite_rec.height)/2;
    }

    world_set_component_to_entity(world, projectile, TRANSFORM_COMP,
        &(Transform_Comp_t) {
            .position=transform.position, .rotation=0.f, .scale=1.f
        }
    );
    world_set_component_to_entity(world, projectile, RIGIDBODY_COMP,
        &(RigidBody_Comp_t) { .velocity=emitter.velocity }
    );
    world_set_component_to_entity(world, projectile, SPRITE_COMP,
        &(Sprite_Comp_t) {
            .texture_id=BULLET_TEXTURE, .z_index=3, .color=WHITE,
            .rec.width=4, .rec.height=4,
        }
    );
    world_set_component_to_entity(world, projectile, BOXCOLLIDER_COMP,
        &(BoxCollider_Comp_t) { .height=4, .width=4 }
    );
    world_set_component_to_entity(world, projectile, PROJECTILE_COMP,
        &(Projectile_Comp_t) {
            .damage=emitter.damage, .duration_timer=emitter.on_screen_duration,
            .is_friendly=emitter.is_friendly, .emitting_entt_id=entt_id,
        }
    );
}
