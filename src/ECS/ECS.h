#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bitmap_macros/bitmap_macros.h"
#include "stb_libs/stb_ds.h"
#define STB_DS_IMPLEMENTATION

#define MAX_COMPONENTS 32
#define SIGNATURE_SIZE BITNSLOTS(MAX_COMPONENTS)

#define MAX_SYSTEMS 32

typedef int16_t Entity_t;
typedef struct { char str[32]; } Name_t;

typedef struct Signature_t {
    uint8_t signature[SIGNATURE_SIZE];
} Signature_t;

// typedef struct {
//     void *comps[MAX_COMPONENTS];
// } CompList_t;

typedef struct Entities_t {
    Entity_t *id_list;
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
    int length;
    int capacity;
    size_t data_type_size;

    struct { int16_t key; Entity_t value; } *by_index;
    struct { Entity_t key; int16_t value; } *by_id;

    bool is_pool_initialized;
} ComponentPool_t;

typedef struct {
    struct { Name_t key; Entity_t value; } *by_name;
    struct { Entity_t key; Name_t value; } *by_id;
} Tags_HT_t;

typedef struct World_t {
    Entity_t biggest_entity_id;
    Entities_t entts_to_add;
    Entities_t entts_to_kill;
    Entities_t  entts_free_ids;
    Signature_t *signatures;
    long signatures_len;

    ComponentPool_t comp_pools[MAX_COMPONENTS];
    System_t systems[MAX_SYSTEMS];

    Tags_HT_t Tags;

    bool is_world_initialized;
} World_t;


Entities_t init_entities(void);

System_t init_system(int n_args, ...);
System_t *system_create_system(void);
void destroy_system(System_t *system);

ComponentPool_t init_comp_pool(size_t comp_type_size);
ComponentPool_t *comp_pool_create_pool(void);
void destroy_pool(ComponentPool_t *pool);


World_t *world_create_world(void);
void destroy_world(World_t *world);

Entity_t world_create_entity(World_t *world);
void world_kill_entity(World_t *world, Entity_t id);

void world_set_component_to_entity(World_t *world, Entity_t id, int comp_type, void *comp);
void *world_get_component_of_entity(World_t *world, Entity_t id, int comp_type);
void world_get_entity_comps_for_system(World_t *world, System_t *system, Entity_t id, void *comps[MAX_COMPONENTS]);
void world_remove_component_from_entity(World_t *world, Entity_t id, int comp_type);
bool world_entity_has_component(World_t *world, Entity_t id, int comp_type);

void world_remove_system(World_t *world, int system_to_remove);
bool world_has_system(World_t *world, int system_to_check);

void world_update(World_t *world);

// Tag management
void tag_entity(Tags_HT_t *tags, Entity_t id, char *name_str);
bool has_tag(Tags_HT_t *tags, Entity_t id, char *name_str);
Entity_t get_tagged_entity(Tags_HT_t *tags, char *name_str);
Name_t get_entity_tag(Tags_HT_t *tags, Entity_t id);
void remove_entity_tag(Tags_HT_t *tags, Entity_t id);

// // Group management
// TODO: Groups
// void group_entity(Entity_t id, char *name_str);
// bool has_group(Entity_t id, char *name_str);
// Entities_t get_grouped_entities(char *name_str);
// void remove_entity_group(Entity_t entity);
