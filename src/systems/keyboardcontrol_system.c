#include "keyboardcontrol_system.h"

#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "event_bus.h"
#include "log_dot_c/log.h"

#include "keypressed_event.h"


static void _on_key_pressed(World_t *world, void *keypressed_event);

void keyboard_control_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t key_pressed_event = { .callback=&_on_key_pressed };
    subscribe_to_event(event_bus, KEY_PRESSED_EVENT, key_pressed_event);

    return;
}

static void _on_key_pressed(World_t *world, void *keypressed_event) {
    if (!world->is_world_initialized) {
        return;
    }
    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;
    log_info("Keyboard key pressed: %c", key_pressed);

    return;
}
