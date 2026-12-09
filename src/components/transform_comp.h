#pragma once

#include <stdint.h>

#include <raylib.h>
#include <raymath.h>


typedef struct Transform_Comp_t {
    Vector2 position;
    float scale;
    float rotation;
} Transform_Comp_t;
