#pragma once

#include <raylib.h>

#include "ECS.h"

typedef struct Camera_Comp_t {
    Camera2D *cam;
    Vector2 min;
    Vector2 max;
} Camera_Comp_t;


ComponentPool_t init_camera_comp_pool(void);
