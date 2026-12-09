#pragma once

#include <stdint.h>

#include <raylib.h>
#include <raymath.h>


typedef struct KeyboardControl_Comp_t {
    Vector2 up_velocity;
    Vector2 down_velocity;
    Vector2 right_velocity;
    Vector2 left_velocity;
} KeyboardControl_Comp_t;
