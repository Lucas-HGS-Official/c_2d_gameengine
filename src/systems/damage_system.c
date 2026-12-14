#pragma once

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "event_bus.h"
// #include "log_dot_c/log.h"


#include "collision_event.h"
#include "boxcollider_comp.h"


static void _on_collision(World_t *world, void *collision_event);


void damage_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t collision_callback = { .callback = &_on_collision };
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

        BoxCollider_Comp_t *boxcollider = world_get_component_of_entity(world, id, BOXCOLLIDER_COMP);
        if (boxcollider->height) {

        }
    }
}

static void _on_collision(World_t *world, void *collision_event) {
    Collision_Event_t collision = *(Collision_Event_t*)collision_event;
    if (world->is_world_initialized || collision.a) {

    }

    // log_info("entity %i is colliding with entity %i", collision.a, collision.b);

    // world_kill_entity(world, collision.a);
    // world_kill_entity(world, collision.b);

    return;
}
