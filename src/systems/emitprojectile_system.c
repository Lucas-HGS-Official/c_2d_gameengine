#pragma once

#include <stdint.h>

#include "ECS.h"
#include "game.h"

#include "projectileemitter_comp.h"
#include "transform_comp.h"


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

            int16_t projectile = world_create_entity(world);
        } else {
            project_emitter->emitting_timer -= dt;
        }
    }

    return;
}
