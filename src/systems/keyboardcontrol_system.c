#include "keyboardcontrol_system.h"

#include <raylib.h>
#include <stdint.h>

#include "ECS.h"
#include "base_system.h"
#include "game.h"
#include "event_bus.h"
#include "keyboardcontrol_comp.h"
#include "log_dot_c/log.h"

#include "keypressed_event.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"


static void _keyboard_control_system_update(System_t *keyboard_control_system, World_t *world, int key);
static void _on_key_pressed(World_t *world, void *keypressed_event);

System_t init_keyboard_control_system(void) {
    System_t new_keyboard_control_system = init_system(3, KEYBOARDCONTROL_COMP, RIGIDBODY_COMP, SPRITE_COMP);
    log_info("movement system initialized");

    return new_keyboard_control_system;
}
void keyboard_control_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t key_pressed_event = { .callback=&_on_key_pressed };
    subscribe_to_event(event_bus, KEY_PRESSED_EVENT, key_pressed_event);

    return;
}
static void _keyboard_control_system_update(System_t *keyboard_control_system, World_t *world, int key) {
    for (int16_t i=0; i<keyboard_control_system->entities.length; i++) {
        int16_t entt_id = keyboard_control_system->entities.id_list[i];
        if (entt_id < 0) {
            continue;
        }

        KeyboardControl_Comp_t *keyboard_control_entt = world_get_component_of_entity(world, entt_id, KEYBOARDCONTROL_COMP);
        RigidBody_Comp_t *rigidbody_entt = world_get_component_of_entity(world, entt_id, RIGIDBODY_COMP);
        Sprite_Comp_t *sprite_entt = world_get_component_of_entity(world, entt_id, SPRITE_COMP);

        switch (key) {
            case KEY_UP:
                rigidbody_entt->velocity = keyboard_control_entt->up_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 0;
                break;

            case KEY_DOWN:
                rigidbody_entt->velocity = keyboard_control_entt->down_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 2;
                break;

            case KEY_RIGHT:
                rigidbody_entt->velocity = keyboard_control_entt->right_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 1;
                break;

            case KEY_LEFT:
                rigidbody_entt->velocity = keyboard_control_entt->left_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 3;
                break;
        }
    }

    return;
}

static void _on_key_pressed(World_t *world, void *keypressed_event) {
    if (!world->is_world_initialized) {
        return;
    }

    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;
    _keyboard_control_system_update(&world->systems[KEYBOARDCONTROL_SYS], world, key_pressed.symbol);

    return;
}
