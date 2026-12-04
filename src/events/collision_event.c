#include "collision_event.h"

#include <stdarg.h>
#include <stdint.h>

#include "ECS.h"
#include "log_dot_c/log.h"


void collision_event_callback(World_t *world, void *collision_event) {
    Collision_Event_t collision = *(Collision_Event_t*)collision_event;

    log_info("entity %i is colliding with entity %i", collision.a, collision.a);

    world_kill_entity(world, collision.a);
    world_kill_entity(world, collision.b);
}
