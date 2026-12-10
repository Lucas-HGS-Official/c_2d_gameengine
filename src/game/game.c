#include "game.h"

#include <stdbool.h>
#include <stdint.h>

#include <raylib.h>
#include <raymath.h>
#include "darray/darray.h"
#include "log_dot_c/log.h"

#include "ECS.h"
#include "assets_manager.h"
#include "event_bus.h"

#include "damage_system.c"
#include "movement_system.c"
#include "collision_system.c"
#include "render_system.c"
#include "animation_system.c"
#include "rendercollider_system.c"
#include "keyboardcontrol_system.c"
#include "camera_system.c"
#include "emitprojectile_system.c"

#include "boxcollider_comp.h"
#include "projectileemitter_comp.h"
#include "camera_comp.h"
#include "animation_comp.h"
#include "rigidbody_comp.h"
#include "sprite_comp.h"
#include "transform_comp.h"
#include "keyboardcontrol_comp.h"

#include "keypressed_event.h"


struct Game_Entts_t {
    int16_t *tile_darr;
    int16_t tank;
    int16_t truck;
    int16_t chopper;
    int16_t radar;

    bool is_game_entts_initialized;
};


Game_t *create_game() {
    Game_t *game = (Game_t*)MemAlloc(sizeof(Game_t));
    *game = (Game_t) {0};

    game->game_entts = (Game_Entts_t*)MemAlloc(sizeof(Game_Entts_t));
    *game->game_entts = (Game_Entts_t) {0};
    game->game_entts->is_game_entts_initialized = true;

    game->screen_size = (Vector2) { .x=WINDOW_WIDTH, .y=WINDOW_HEIGHT };
    game->title = "raylib [core] example - basic window";

    InitWindow((int)game->screen_size.x, (int)game->screen_size.y, game->title);
    SetWindowState(FLAG_WINDOW_UNDECORATED);
    SetTargetFPS(FPS);

    if (IsWindowReady()) {
        game->is_running = true;
        log_info("Window initialized");
    } else {
        log_error("Raylib window not correctly initialized");
    }

    game->world = world_create_world();
    game->assets_manager = init_assets_manager();
    game->event_bus = create_eventbus();

    return game;
}
void run_game(Game_t *game) {
    setup_game(game);
    while (game->is_running) {
        process_input(game);
        update_game(game, GetFrameTime());
        render_game(game);
    }

    return;
}
void destroy_game(Game_t *game) {
    if (game->assets_manager != NULL) {
        destroy_assets_manager(game->assets_manager);
    }
    if (game->world != NULL) {
        destroy_world(game->world);
    }
    if (game->game_entts->is_game_entts_initialized) {
        darray_free(game->game_entts->tile_darr);
        MemFree(game->game_entts);
    }
    if (game->event_bus->is_eventbus_initialized) {
        destroy_eventbus(game->event_bus);
    }
    if (IsWindowReady()) {
        CloseWindow();
        MemFree(game);
    }

    return;
}

void process_input(Game_t *game) {
    if (IsKeyPressed(KEY_ESCAPE)) {
        game->is_running = false;
    }
    if (IsKeyPressed(KEY_D)) {
        game->is_debugging = !game->is_debugging;
    }
    int key_pressed = -1;
    while (key_pressed != 0) {
        key_pressed = GetKeyPressed();
        if (key_pressed == 0) { break; }
        KeyPressed_Event_t key_pressed_event = { .symbol=key_pressed };
        emit_event(game->world, game->event_bus, KEY_PRESSED_EVENT, &key_pressed_event);
    }

    return;
}
void update_game(Game_t *game, float dt) {
    System_t *systems = game->world->systems;

    event_bus_reset(game->event_bus);

    damage_system_subscribe_to_events(game->event_bus);
    keyboard_control_system_subscribe_to_events(game->event_bus);

    movement_system_update(&systems[MOVEMENT_SYS], game->world, dt);
    animation_system_update(&systems[ANIMATION_SYS], game->world, dt);
    collision_system_update(&systems[COLLISION_SYS], game, game->world);
    damage_system_update(&systems[DAMAGE_SYS], game->world);
    camera_system_update(&systems[CAMERA_SYS], game->world);
    emit_projectile_system_update(&systems[EMITPROJECTILE_SYS], game->world, dt);

    world_update(game->world);

    return;
}
void render_game(Game_t *game) {
    System_t *systems = game->world->systems;
    BeginDrawing();

        ClearBackground(RAYWHITE);

        render_system_update(&systems[RENDER_SYS], &game->camera, game->world, game->assets_manager);
        rendercollider_system_update(&systems[RENDERCOLLIDER_SYS], &game->camera, game->world, game->is_debugging);

    EndDrawing();

    return;
}


void setup_game(Game_t *game) {
    World_t *world = game->world;
    ComponentPool_t *comp_pools = world->comp_pools;
    System_t *systems = world->systems;

    comp_pools[TRANSFORM_COMP] = init_comp_pool(sizeof(Transform_Comp_t));
    log_info("transform component pool initialized");

    comp_pools[RIGIDBODY_COMP] = init_comp_pool(sizeof(RigidBody_Comp_t));
    log_info("rigid-body component pool initialized");

    comp_pools[SPRITE_COMP] = init_comp_pool(sizeof(Sprite_Comp_t));
    log_info("sprite component pool initialized");

    comp_pools[ANIMATION_COMP] = init_comp_pool(sizeof(Animation_Comp_t));
    log_info("animation component pool initialized");

    comp_pools[BOXCOLLIDER_COMP] = init_comp_pool(sizeof(BoxCollider_Comp_t));
    log_info("bos collider component pool initialized");

    comp_pools[KEYBOARDCONTROL_COMP] = init_comp_pool(sizeof(KeyboardControl_Comp_t));
    log_info("keyboard control component pool initialized");

    comp_pools[CAMERA_COMP] = init_comp_pool(sizeof(Camera_Comp_t));
    log_info("camera component pool initialized");

    comp_pools[PROJECTILEEMITTER_COMP] = init_comp_pool(sizeof(ProjectileEmitter_comp_t));
    log_info("projectile emitter component pool initialized");



    systems[MOVEMENT_SYS] = init_system(2, TRANSFORM_COMP, RIGIDBODY_COMP);
    log_info("movement system initialized");

    systems[RENDER_SYS] = init_system(2, TRANSFORM_COMP, SPRITE_COMP);
    log_info("render system initialized");

    systems[ANIMATION_SYS] = init_system(2, SPRITE_COMP, ANIMATION_COMP);
    log_info("animation system initialized");

    systems[COLLISION_SYS] = init_system(2, TRANSFORM_COMP, BOXCOLLIDER_COMP);
    log_info("collision system initialized");

    systems[RENDERCOLLIDER_SYS] = init_system(2, TRANSFORM_COMP, BOXCOLLIDER_COMP);
    log_info("render collider system initialized");

    systems[DAMAGE_SYS] = init_system(1, BOXCOLLIDER_COMP);
    log_info("damage system initialized");

    systems[KEYBOARDCONTROL_SYS] = init_system(3, KEYBOARDCONTROL_COMP, RIGIDBODY_COMP, SPRITE_COMP);
    log_info("keyboard control system initialized");

    systems[CAMERA_SYS] = init_system(2, CAMERA_COMP, TRANSFORM_COMP);
    log_info("collision system initialized");

    systems[EMITPROJECTILE_SYS] = init_system(2, PROJECTILEEMITTER_COMP, TRANSFORM_COMP);
    log_info("emit projectile system initilized");


    game_load_lvl(game, 0);

    return;
}

void game_load_lvl(Game_t *game, LEVELS_E lvl_to_load) {
    AssetsManager_t *assets_manager = game->assets_manager;
    World_t *world = game->world;
    Game_Entts_t *entts = game->game_entts;


    assets_manager_add_texture(assets_manager, "assets/images/tank-panther-right.png", TANK_PANTHER_RIGHT_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/truck-ford-left.png", TRUCK_FORD_LEFT_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/tilemaps/jungle.png", TILESET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/chopper-spritesheet.png", CHOPPER_SPRITESHEET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/radar.png", RADAR_SPRITESHEET_TEXTURE);
    assets_manager_add_texture(assets_manager, "assets/images/bullet.png", BULLET_TEXTURE);


    Transform_Comp_t tank_transform = {
        .position = (Vector2) { .x=10, .y=3 },
        .rotation = 0.f,
        .scale = 1.f,
    };
    RigidBody_Comp_t tank_rigidbody = {
        .velocity = (Vector2) { .x=10, .y=0 },
    };
    Sprite_Comp_t tank_sprite = {
        .texture_id = TANK_PANTHER_RIGHT_TEXTURE,
        .rec.height = 32,
        .rec.width = 32,
        .z_index = 1,
        .color = WHITE,
    };
    BoxCollider_Comp_t tank_boxcollider = tank_sprite.rec;
    entts->tank = world_create_entity(world);
    world_set_component_to_entity(world, entts->tank, RIGIDBODY_COMP, &tank_rigidbody);
    world_set_component_to_entity(world, entts->tank, TRANSFORM_COMP, &tank_transform);
    world_set_component_to_entity(world, entts->tank, SPRITE_COMP, &tank_sprite);
    world_set_component_to_entity(world, entts->tank, BOXCOLLIDER_COMP, &tank_boxcollider);


    Transform_Comp_t chopper_transform = {
        .position = (Vector2) { .x=10, .y=50 },
        .rotation = 0.f,
        .scale = 1.f,
    };
    RigidBody_Comp_t chopper_rigidbody = {
        .velocity = (Vector2) { 0 },
    };
    Sprite_Comp_t chopper_sprite = {
        .texture_id = CHOPPER_SPRITESHEET_TEXTURE,
        .rec.height = 32,
        .rec.width = 32,
        .z_index = 1,
        .color = WHITE,
    };
    Animation_Comp_t chopper_animation = {
        .num_frames = 2,
        .frame_time = .1f,
        .is_looping = true,
        .timer = chopper_animation.frame_time,
    };
    BoxCollider_Comp_t chopper_boxcollider = chopper_sprite.rec;
    KeyboardControl_Comp_t chopper_keyboard_control = {
        .up_velocity.y=-150,
        .down_velocity.y=150,
        .left_velocity.x=-150,
        .right_velocity.x=150,
    };
    ProjectileEmitter_comp_t chopper_emitter = {
        .emitting_entt_id=entts->chopper,
        .is_friendly=true,

        .damage=1,
        .on_screen_duration=10.f,
        .emitting_frequency=1.f,
        .velocity.x=100,

        .emitting_timer=chopper_emitter.emitting_frequency,
    };
    entts->chopper = world_create_entity(world);
    world_set_component_to_entity(world, entts->chopper, RIGIDBODY_COMP, &chopper_rigidbody);
    world_set_component_to_entity(world, entts->chopper, TRANSFORM_COMP, &chopper_transform);
    world_set_component_to_entity(world, entts->chopper, SPRITE_COMP, &chopper_sprite);
    world_set_component_to_entity(world, entts->chopper, ANIMATION_COMP, &chopper_animation);
    world_set_component_to_entity(world, entts->chopper, BOXCOLLIDER_COMP, &chopper_boxcollider);
    world_set_component_to_entity(world, entts->chopper, KEYBOARDCONTROL_COMP, &chopper_keyboard_control);
    world_set_component_to_entity(world, entts->chopper, PROJECTILEEMITTER_COMP, &chopper_emitter);


    Transform_Comp_t radar_transform = {
        .position = (Vector2) { .x=WINDOW_WIDTH-64 - 3, .y=3 },
        .rotation = 0.f,
        .scale = 1.f,
    };
    RigidBody_Comp_t radar_rigidbody = { 0 };
    Sprite_Comp_t radar_sprite = {
        .texture_id = RADAR_SPRITESHEET_TEXTURE,
        .rec.height = 64,
        .rec.width = 64,
        .z_index = 2,
        .is_fixed = true,
        .color = WHITE,
    };
    Animation_Comp_t radar_animation = {
        .num_frames = 8,
        .frame_time = .05f,
        .is_looping = true,
        .timer = radar_animation.frame_time,
    };
    entts->radar = world_create_entity(world);
    world_set_component_to_entity(world, entts->radar, RIGIDBODY_COMP, &radar_rigidbody);
    world_set_component_to_entity(world, entts->radar, TRANSFORM_COMP, &radar_transform);
    world_set_component_to_entity(world, entts->radar, SPRITE_COMP, &radar_sprite);
    world_set_component_to_entity(world, entts->radar, ANIMATION_COMP, &radar_animation);


    int tile_size = 32;
    float tile_scale = 2.f;
    int num_cols = 25;
    int num_rows = 20;

    char *map_file = LoadFileText("assets/tilemaps/jungle.map");

    int x=0;
    int y=0;
    for (int i=0; y<num_rows && x<num_cols; i++) {
        if (map_file[i] == ',') {
            int num = 0;

            num = map_file[i-2] - '0';
            int src_rec_y = num*tile_size;

            num = map_file[i-1] - '0';
            int src_rec_x = num*tile_size;

            float tile_true_size = tile_scale*tile_size;
            Transform_Comp_t tile_transform = {
                .position={ .x=x*tile_true_size, .y=y*tile_true_size },
                .rotation=0.f,
                .scale=tile_scale,
            };

            Rectangle src_rec = {
                .x=src_rec_x,
                .y=src_rec_y,
                .width=tile_size,
                .height=tile_size,
            };
            Sprite_Comp_t tile_sprite = {
                .texture_id=TILESET_TEXTURE,
                .rec = src_rec,
                .z_index = 0,
                .color = WHITE,
            };

            int16_t new_tile = world_create_entity(world);
            darray_push(entts->tile_darr, new_tile);
            world_set_component_to_entity(world, new_tile, TRANSFORM_COMP, &tile_transform);
            world_set_component_to_entity(world, new_tile, SPRITE_COMP, &tile_sprite);

            x++;
            if (x>=num_cols-1) {
                x=0;
                y++;
            }
        }
    }

    UnloadFileText(map_file);


    game->camera = (Camera2D) {
        .offset={ .x=WINDOW_WIDTH/2.f, .y=WINDOW_HEIGHT/2.f },
        .zoom=1.f,
        .target={
            .x=chopper_transform.position.x, .y=chopper_transform.position.y
        },
    };
    float tile_real_size = tile_size*tile_scale;
    Camera_Comp_t chopper_camera = {
        .cam=&game->camera,
        .min={
            .x=WINDOW_WIDTH/2.f,
            .y=WINDOW_HEIGHT/2.f
        },
        .max={
            .x=(tile_real_size*num_cols)-WINDOW_WIDTH/2.f,
            .y=(tile_real_size*num_rows)-WINDOW_HEIGHT/2.f
        },
    };
    world_set_component_to_entity(world, entts->chopper, CAMERA_COMP, &chopper_camera);


    Transform_Comp_t truck_transform = {
        .position = (Vector2) { .x=100, .y=3 },
        .scale=1.f,
    };
    Sprite_Comp_t truck_sprite = {
        .color=WHITE,
        .texture_id=TRUCK_FORD_LEFT_TEXTURE,
        .rec.height=32,
        .rec.width=32,
        .z_index=2,
    };
    RigidBody_Comp_t truck_rigidbody = {
        .velocity = (Vector2) { .x=-20, .y=0 },
    };
    BoxCollider_Comp_t truck_boxcollider = truck_sprite.rec;
    entts->truck = world_create_entity(world);
    world_set_component_to_entity(world, entts->truck, TRANSFORM_COMP, &truck_transform);
    world_set_component_to_entity(world, entts->truck, SPRITE_COMP, &truck_sprite);
    world_set_component_to_entity(world, entts->truck, RIGIDBODY_COMP, &truck_rigidbody);
    world_set_component_to_entity(world, entts->truck, BOXCOLLIDER_COMP, &truck_boxcollider);

    return;
}
