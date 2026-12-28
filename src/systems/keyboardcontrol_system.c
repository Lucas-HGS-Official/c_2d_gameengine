#pragma once

#include <raylib.h>
#include <stdint.h>

#include "ECS.h"
#include "game.h"
#include "event_bus.h"
#include "keyboardcontrol_comp.h"

#include "keypressed_event.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"


static void _keyboard_control_system_update(System_t *keyboard_control_system, World_t *world, int key);
static void _keyboardcontrol_system_on_key_pressed(World_t *world, void *keypressed_event);


void keyboard_control_system_subscribe_to_events(EventBus_t *event_bus) {
    EventCallack_t key_pressed_event = { .callback=&_keyboardcontrol_system_on_key_pressed };
    subscribe_to_event(event_bus, KEY_PRESSED_EVENT, key_pressed_event);

    return;
}
static void _keyboard_control_system_update(System_t *keyboard_control_system, World_t *world, int key) {
    for (int i=0; i<keyboard_control_system->entities.length; i++) {
        Entity_t id = keyboard_control_system->entities.id_list[i];
        if (id < 0) {
            continue;
        }

        void *comps[MAX_COMPONENTS] = {0};
        world_get_entity_comps_for_system(world, keyboard_control_system, id, comps);

        KeyboardControl_Comp_t *keyboard_control = comps[KEYBOARDCONTROL_COMP];
        RigidBody_Comp_t *rigidbody = comps[RIGIDBODY_COMP];
        Sprite_Comp_t *sprite_entt = comps[SPRITE_COMP];

        switch (key) {
            case KEY_UP:
                rigidbody->velocity = keyboard_control->up_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 0;
                break;

            case KEY_DOWN:
                rigidbody->velocity = keyboard_control->down_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 2;
                break;

            case KEY_RIGHT:
                rigidbody->velocity = keyboard_control->right_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 1;
                break;

            case KEY_LEFT:
                rigidbody->velocity = keyboard_control->left_velocity;
                sprite_entt->rec.y = sprite_entt->rec.height * 3;
                break;
        }
    }

    return;
}

static void _keyboardcontrol_system_on_key_pressed(World_t *world, void *keypressed_event) {
    if (!world->is_world_initialized) {
        return;
    }

    KeyPressed_Event_t key_pressed = *(KeyPressed_Event_t*)keypressed_event;
    _keyboard_control_system_update(&world->systems[KEYBOARDCONTROL_SYS], world, key_pressed.symbol);

    return;
}
