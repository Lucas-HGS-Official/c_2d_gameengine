#include "event_bus.h"

#include <raylib.h>

EventBus_t *create_eventbus(void) {
    EventBus_t *new_eventbus = MemAlloc(sizeof(EventBus_t));
    *new_eventbus = (EventBus_t) {0};

    return new_eventbus;
}
void destroy_eventbus(EventBus_t *event_bus) {
    EventCallack_t *event_listeners = event_bus->event_listeners;
    for (int i=0; i < MAX_EVENTS; i++) {
        MemFree(event_listeners->list);
    }
    MemFree(event_bus);

    return;
}

void subscribe_to_event(void);
void emit_event(void);
