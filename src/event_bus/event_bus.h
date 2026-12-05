#pragma once

#include <stdarg.h>
#include <stdbool.h>
#include <stdint.h>

#include "ECS.h"


#define MAX_EVENTS 32


typedef struct EventCallack_t {
    void (*callback)(World_t *, void *);
    int16_t listener;
} EventCallack_t;


typedef struct EventBus_t {
    EventCallack_t *subscribers[MAX_EVENTS];

    bool is_eventbus_initialized;
} EventBus_t;


EventBus_t *create_eventbus(void);
void destroy_eventbus(EventBus_t *event_bus);

void subscribe_to_event(EventBus_t *event_bus, int event_type, EventCallack_t callback);
void emit_event(World_t *world, EventBus_t *event_bus, int16_t emitter, int event_type, void *event);
