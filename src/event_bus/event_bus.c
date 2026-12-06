#include "event_bus.h"

#include <stdarg.h>
#include <stdint.h>

#include <raylib.h>
#include "ECS.h"
#include "log_dot_c/log.h"
#include "darray/darray.h"


EventBus_t *create_eventbus(void) {
    EventBus_t *new_eventbus = MemAlloc(sizeof(EventBus_t));
    *new_eventbus = (EventBus_t) {0};

    new_eventbus->is_eventbus_initialized = true;

    return new_eventbus;
}
void destroy_eventbus(EventBus_t *event_bus) {
    event_bus_reset(event_bus);
    MemFree(event_bus);

    return;
}

void event_bus_reset(EventBus_t *event_bus) {
    for (int i=0; i < MAX_EVENTS; i++) {
        if (darray_size(event_bus->subscribers[i]) > 0) {
            darray_free(event_bus->subscribers[i]);
            event_bus->subscribers[i] = NULL;
        }
    }

    return;
}

void subscribe_to_event(EventBus_t *event_bus, int event_type, EventCallack_t callback) {
    darray_push(event_bus->subscribers[event_type], callback);

    return;
}
void emit_event(World_t *world, EventBus_t *event_bus, int event_type, void *event) {
    EventCallack_t *active_subs = event_bus->subscribers[event_type];

    for (int i=darray_size(active_subs)-1; i>=0; i--) {
        active_subs[i].callback(world, event);
        // log_info("Emitted event type: %i", event_type);
    }

    return;
}
