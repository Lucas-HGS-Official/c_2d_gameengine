#pragma once

#include "event_bus.h"


System_t init_keyboard_control_system(void);
void keyboard_control_system_subscribe_to_events(EventBus_t *event_bus);
