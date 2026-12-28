#pragma once

#include <stdbool.h>

#include <raylib.h>
#include <raymath.h>

#include "ECS.h"
#include "assets_manager.h"
#include "event_bus.h"


typedef enum TEXTURES_E {
    TANK_PANTHER_RIGHT_TEXTURE,
    TILESET_TEXTURE,
    CHOPPER_SPRITESHEET_TEXTURE,
    RADAR_SPRITESHEET_TEXTURE,
    TRUCK_FORD_LEFT_TEXTURE,
    BULLET_TEXTURE,

    NUM_TEXTURES,
} TEXTURES_E;

typedef enum {
    ARIAL_FONT,
    CHARRIOT_FONT,
} FONTS_E;

typedef enum COMPONENTS_E {
    TRANSFORM_COMP,
    RIGIDBODY_COMP,
    SPRITE_COMP,
    ANIMATION_COMP,
    BOXCOLLIDER_COMP,
    KEYBOARDCONTROL_COMP,
    CAMERA_COMP,
    PROJECTILEEMITTER_COMP,
    PROJECTILE_COMP,
    HEALTH_COMP,

    NUM_COMPONENTS,
} COMPONENTS_E;

typedef enum SYSTEMS_E {
    MOVEMENT_SYS,
    RENDER_SYS,
    ANIMATION_SYS,
    COLLISION_SYS,
    RENDERCOLLIDER_SYS,
    DAMAGE_SYS,
    KEYBOARDCONTROL_SYS,
    CAMERA_SYS,
    EMITPROJECTILE_SYS,
    PROJECTILELIFE_SYS,

    NUM_SYSTEMS,
} SYSTEMS_E;

typedef enum EVENTS_E {
    COLLISION_EVENT,
    KEY_PRESSED_EVENT,

    NUM_EVENTS,
} EVENTS_E;

typedef enum LEVELS_E {
    FIRST_LVL,

    NUM_LVLS,
} LEVELS_E ;

static const int WINDOW_WIDTH = 800;
static const int WINDOW_HEIGHT = 600;

static const int FPS = 60;

typedef struct Game_Entts_t Game_Entts_t;

typedef struct Game_t {
    Game_Entts_t *game_entts;
    World_t *world;
    AssetsManager_t *assets_manager;
    EventBus_t *event_bus;
    char *title;
    bool is_running;
    bool is_debugging;
    Vector2 screen_size;
    Camera2D camera;
} Game_t;


Game_t *create_game(void);
void run_game(Game_t *game);
void destroy_game(Game_t *game);

void process_input(Game_t *game);
void update_game(Game_t *game, float dt);
void render_game(Game_t *game);
void setup_game(Game_t *game);

void game_load_lvl(Game_t *game, LEVELS_E lvl_to_load);
