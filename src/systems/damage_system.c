#include "damage_system.h"

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "event_bus.h"
#include "log_dot_c/log.h"

#include "base_system.h"

#include "collision_event.h"
#include "boxcollider_comp.h"


static void _on_collision(World_t *world, void *collision_event);


System_t init_damage_system(void) {
    int comp_arr[1]={BOXCOLLIDER_COMP};
    System_t new_damage_system = init_system(comp_arr, 1);
    log_info("damage system initialized");

    return new_damage_system;
}
void damage_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t collision_callback = { .callback = &_on_collision };
    subscribe_to_event(event_bus, COLLISION_EVENT, collision_callback);

    return;
}
void damage_system_update(System_t *damage_system, World_t *world) {
    int16_t n_entitites = damage_system->entities.length;
    for (int16_t i=0; i<n_entitites; i++) {
        int16_t entt_id = damage_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        BoxCollider_Comp_t *boxcollider_entt = SYSTEM_GET_COMP(world, BOXCOLLIDER_COMP, entt_id);
    }
}

static void _on_collision(World_t *world, void *collision_event) {
    Collision_Event_t collision = *(Collision_Event_t*)collision_event;

    log_info("entity %i is colliding with entity %i", collision.a, collision.b);

    world_kill_entity(world, collision.a);
    world_kill_entity(world, collision.b);

    return;
}
