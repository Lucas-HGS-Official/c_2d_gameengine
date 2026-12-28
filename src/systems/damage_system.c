#pragma once

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "event_bus.h"


#include "collision_event.h"
#include "boxcollider_comp.h"
#include "health_comp.h"
#include "projectile_comp.h"


static void _damage_system_on_collision(World_t *world, void *collision_event);
static inline void _player_projectile(World_t *world, Entity_t player, Entity_t projectile);
static inline void _enemy_projectile(World_t *world, Entity_t enemy, Entity_t projectile);


void damage_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t collision_callback = { .callback = &_damage_system_on_collision };
    subscribe_to_event(event_bus, COLLISION_EVENT, collision_callback);

    return;
}
void damage_system_update(System_t *damage_system, World_t *world) {
    int n_entitites = damage_system->entities.length;
    for (int i=0; i<n_entitites; i++) {
        Entity_t id = damage_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, damage_system, id, comps);

        BoxCollider_Comp_t *boxcollider = comps[BOXCOLLIDER_COMP];
        if (boxcollider->height) {

        }
    }
}

static void _damage_system_on_collision(World_t *world, void *collision_event) {
    Collision_Event_t collision = *(Collision_Event_t*)collision_event;

    Entity_t a = collision.a;
    Entity_t b = collision.b;

    bool is_a_projectile = world_entity_has_component(world, a, PROJECTILE_COMP);
    bool is_b_projectile = world_entity_has_component(world, b, PROJECTILE_COMP);

    bool is_a_player = world_entity_has_component(world, a, CAMERA_COMP);
    bool is_b_player = world_entity_has_component(world, b, CAMERA_COMP);

    bool is_a_enemy =   !world_entity_has_component(world, a, CAMERA_COMP)
                        && world_entity_has_component(world, a, PROJECTILEEMITTER_COMP);
    bool is_b_enemy =   !world_entity_has_component(world, b, CAMERA_COMP)
                        && world_entity_has_component(world, b, PROJECTILEEMITTER_COMP);

    if (is_a_player && is_b_projectile) { _player_projectile(world, a, b); }
    if (is_a_projectile && is_b_player) { _player_projectile(world, b, a); }

    if (is_a_enemy && is_b_projectile) { _enemy_projectile(world, a, b); }
    if (is_a_projectile && is_b_enemy) { _enemy_projectile(world, b, a); }

    return;
}


static inline void _player_projectile(World_t *world, Entity_t player, Entity_t projectile) {
    Projectile_Comp_t *projectile_comp = world_get_component_of_entity(world, projectile, PROJECTILE_COMP);
    if (projectile_comp->emitting_entt_id == player) { return; }
    if (!projectile_comp->is_friendly) {
        Health_Comp_t *health_comp = world_get_component_of_entity(world, player, HEALTH_COMP);
        *health_comp -= projectile_comp->damage;

        if (*health_comp<=0) { world_kill_entity(world, player); }
        world_kill_entity(world, projectile);
    }

    return;
}
static inline void _enemy_projectile(World_t *world, Entity_t enemy, Entity_t projectile) {
    Projectile_Comp_t *projectile_comp = world_get_component_of_entity(world, projectile, PROJECTILE_COMP);
    if (projectile_comp->emitting_entt_id == enemy) { return; }
    if (projectile_comp->is_friendly) {
        Health_Comp_t *health_comp = world_get_component_of_entity(world, enemy, HEALTH_COMP);
        *health_comp -= projectile_comp->damage;

        if (*health_comp<=0) { world_kill_entity(world, enemy); }
        world_kill_entity(world, projectile);
    }

    return;
}
