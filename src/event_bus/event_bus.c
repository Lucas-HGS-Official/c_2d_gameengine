#include "event_bus.h"

#include "stdlib.h"

#include <raylib.h>
#include "darray/darray.h"


EventBus_t *create_eventbus(void) {
    EventBus_t *new_eventbus = MemAlloc(sizeof(EventBus_t));
    *new_eventbus = (EventBus_t) {0};

    return new_eventbus;
}
void destroy_eventbus(EventBus_t *event_bus) {
    EventCallack_t **event_listeners = event_bus->event_listeners;
    for (int i=0; i < MAX_EVENTS; i++) {
        event_listeners[i]->callback = NULL;
    }
    darray_free(event_bus->emitted_events);
    MemFree(event_bus);

    return;
}

void subscribe_to_event(EventBus_t *event_bus, int event_type, EventCallack_t callback) {
    darray_push(event_bus->event_listeners[event_type], callback);

    return;
}
void emit_event(EventBus_t *event_bus, int event_type){
    darray_push(event_bus->emitted_events, event_type);

    return;
}
