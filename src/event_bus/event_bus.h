#pragma once

typedef struct EventBus_t {

} EventBus_t;


EventBus_t *create_eventbus(void);
void destroy_eventbus(EventBus_t *event_bus);

void subscribe_to_event(void);
void emit_event(void);
