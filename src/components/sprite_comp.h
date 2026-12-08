#pragma once

#include <stdbool.h>
#include <stdint.h>

#include <raylib.h>
#include <raymath.h>

#include "ECS.h"
#include "game.h"


typedef struct Sprite_Comp_t {
    Color color;
    Rectangle rec;
    Vector2 origin;
    uint32_t z_index;
    TEXTURES_E texture_id;
    bool is_fixed;
} Sprite_Comp_t;

ComponentPool_t init_sprite_comp_pool(void);
