#include "collision_event.h"

#include <stdarg.h>
#include <stdint.h>

#include "ECS.h"
#include "log_dot_c/log.h"


void collision_event_callback(int n_args, ...) {
    World_t *world = NULL;
    Collision_Event_t collision = {0};
    va_list args;

    va_start(args, n_args);

    world = (World_t*)va_arg(args, World_t*);
    log_info("the world is initilized %i", world->is_world_initialized);

    collision.a = (int16_t)va_arg(args, int);
    log_info("entity %i", collision.a);

    collision.b = (int16_t)va_arg(args, int);
    log_info("entity %i", collision.b);

    va_end(args);

    log_info("entity %i is colliding with entity %i", collision.a, collision.a);

    world_kill_entity(world, collision.a);
    world_kill_entity(world, collision.b);
}
