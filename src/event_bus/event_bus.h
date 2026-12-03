#pragma once

#include <stdarg.h>

#define MAX_EVENTS 32

typedef enum EVENTS_E {

    NUM_EVENTS,
} EVENTS_E;


typedef struct EventCallack_t {
    void (**list)(int n_args, ...);
    int len;
} EventCallack_t;


typedef struct EventBus_t {
    EventCallack_t event_listeners[MAX_EVENTS];
} EventBus_t;


EventBus_t *create_eventbus(void);
void destroy_eventbus(EventBus_t *event_bus);

void subscribe_to_event(void);
void emit_event(void);
