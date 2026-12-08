#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bitmap_macros/bitmap_macros.h"


#define MAX_ENTITY_PER_SYSTEM 200

#define MAX_COMPONENTS 32
#define SIGNATURE_SIZE BITSLOT(MAX_COMPONENTS)

#define MAX_SYSTEMS 32


typedef struct Signature_t {
    char signature[SIGNATURE_SIZE];
} Signature_t;

typedef struct Entities_t {
    int16_t *id_list;
    int16_t length;
    bool is_enttities_initialized;
} Entities_t;

typedef struct System_t {
    Signature_t requirement;
    Entities_t entities;

    bool is_system_initialized;
} System_t;

typedef struct ComponentPool_t {
    void *data;
    int16_t length;
    size_t data_type_size;

    void (*resize) (struct ComponentPool_t *, int16_t);
    void (*set_comp) (struct ComponentPool_t *, int16_t, void *);
    void *(*get_comp) (struct ComponentPool_t *, int16_t);
    void (*remove_comp) (struct ComponentPool_t *, int16_t);

    bool is_pool_initialized;
} ComponentPool_t;

typedef struct World_t {
    int16_t biggest_entity_id;
    Entities_t entts_to_add;
    Entities_t entts_to_kill;
    Entities_t  entts_free_ids;
    Signature_t *signatures;
    int16_t signatures_len;

    ComponentPool_t comp_pools[MAX_COMPONENTS];
    int comp_pools_size;
    System_t systems[MAX_SYSTEMS];
    int systems_size;

    bool is_world_initialized;
} World_t;


Entities_t init_entities(void);

System_t init_system(int n_args, ...);


World_t *world_create_world(void);
void destroy_world(World_t *world);

// int world_create_new_comp_pool(World_t *world, ComponentPool_t (*init_comp_pool_func)(void), int16_t comp_pool_id);
// int world_create_new_system(World_t *world, System_t (*init_system_func)(void), int16_t system_id);

int16_t world_create_entity(World_t *world);
void world_kill_entity(World_t *world, int16_t entt_id);

void world_set_component_to_entity(World_t *world, int16_t entt_id, int comp_type, void *comp);
void *world_get_component_of_entity(World_t *world, int16_t entt_id, int comp_type);
void world_remove_component_from_entity(World_t *world, int16_t entt_id, int comp_type);
bool world_entity_has_component(World_t *world, int16_t entt_id, int comp_type);

void world_remove_system(World_t *world, int system_to_remove);
bool world_has_system(World_t *world, int system_to_check);
void world_update(World_t *world);
