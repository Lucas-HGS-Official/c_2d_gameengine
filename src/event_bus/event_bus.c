#include "event_bus.h"

#include <stdarg.h>

#include <raylib.h>
#include "log_dot_c/log.h"
#include "darray/darray.h"


EventBus_t *create_eventbus(void) {
    EventBus_t *new_eventbus = MemAlloc(sizeof(EventBus_t));
    *new_eventbus = (EventBus_t) {0};

    return new_eventbus;
}
void destroy_eventbus(EventBus_t *event_bus) {
    EventCallack_t **subscribers = event_bus->subscribers;
    for (int i=0; i < MAX_EVENTS; i++) {
        subscribers[i]->callback = NULL;
    }
    MemFree(event_bus);

    return;
}

void subscribe_to_event(EventBus_t *event_bus, int event_type, EventCallack_t callback) {
    darray_push(event_bus->subscribers[event_type], callback);

    return;
}
void emit_event(EventBus_t *event_bus, int event_type, int n_args, ...) {
    EventCallack_t *active_subs = event_bus->subscribers[event_type];
    for (int i=darray_size(active_subs)-1; i>=0; i--) {
        va_list args;
        va_start(args, n_args);
        active_subs[i].callback(n_args, args);
        va_end(args);

        active_subs[i].callback = NULL;

        log_info("current size of subs: %i", darray_size(active_subs));
    }

    return;
}
