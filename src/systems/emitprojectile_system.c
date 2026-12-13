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

#include "keypressed_event.h"


static void _emit_projectile_on_update(World_t *world, Transform_Comp_t transform, ProjectileEmitter_comp_t emitter, int16_t entt_id);
static void _emit_projectile_on_keypressed_event(World_t *world, void *keypressed_event);


void emit_projectile_system_update(System_t *emit_projectile_system, World_t *world, float dt) {
    int16_t n_entitites = emit_projectile_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = emit_projectile_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        ProjectileEmitter_comp_t *project_emitter = world_get_component_of_entity(world, entt_id, PROJECTILEEMITTER_COMP);
        Transform_Comp_t *transform = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);

        if (project_emitter->emitting_frequency==0) {
            continue;
        }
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

void emitprojectile_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t keypressed_callback = { .callback=&_emit_projectile_on_keypressed_event };
    subscribe_to_event(event_bus, KEY_PRESSED_EVENT, keypressed_callback);

    return;
}


static void _emit_projectile_on_keypressed_event(World_t *world, void *keypressed_event) {
    if (!world->is_world_initialized) {
        return;
    }

    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;
    if (key_pressed.symbol != KEY_SPACE) {
        return;
    }

    System_t *emit_projectile_system = &world->systems[EMITPROJECTILE_SYS];
    int16_t n_entitites = emit_projectile_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = emit_projectile_system->entities.id_list[i];
        if (entt_id < 0 || !world_entity_has_component(world, entt_id, CAMERA_COMP)) {
            continue;
        }

        ProjectileEmitter_comp_t *project_emitter = world_get_component_of_entity(world, entt_id, PROJECTILEEMITTER_COMP);
        Transform_Comp_t *transform = world_get_component_of_entity(world, entt_id, TRANSFORM_COMP);
        RigidBody_Comp_t *rigidbody = world_get_component_of_entity(world, entt_id, RIGIDBODY_COMP);

        Vector2 projectile_velocity=project_emitter->velocity;
        int direction_x = 0;
        int direction_y = 0;
        if (rigidbody->velocity.x > 0) direction_x = +1; if (rigidbody->velocity.x < 0) direction_x = -1;
        if (rigidbody->velocity.y > 0) direction_y = +1; if (rigidbody->velocity.y < 0) direction_y = -1;

        projectile_velocity.x=project_emitter->velocity.x*direction_x;
        projectile_velocity.y=project_emitter->velocity.y*direction_y;

        ProjectileEmitter_comp_t projetile_emitted= *project_emitter;
        projetile_emitted.velocity = projectile_velocity;

        _emit_projectile_on_update(world, *transform, projetile_emitted, entt_id);
    }

    return;
}
