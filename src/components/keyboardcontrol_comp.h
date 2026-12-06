#pragma once

#include <stdint.h>

#include <raylib.h>
#include <raymath.h>

#include "ECS.h"


typedef struct KeyboardControl_Comp_t {
    Vector2 up_velocity;
    Vector2 down_velocity;
    Vector2 right_velocity;
    Vector2 left_velocity;
} KeyboardControl_Comp_t;


ComponentPool_t init_keyboard_control_comp_pool(void);
