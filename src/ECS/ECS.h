#pragma once

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "bitmap_macros/bitmap_macros.h"


#define MAX_TAGS_HT_LENGTH 200
#define MAX_GROUPS_HT_LENGTH 200

#define MAX_ENTITY_PER_SYSTEM 200

#define MAX_COMPONENTS 32
#define SIGNATURE_SIZE BITSLOT(MAX_COMPONENTS)

#define MAX_SYSTEMS 32

typedef int16_t Entity_t;

typedef struct Signature_t {
    uint8_t signature[SIGNATURE_SIZE];
} Signature_t;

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
    long length;
    size_t data_type_size;

    bool is_pool_initialized;
} ComponentPool_t;

typedef struct Tag_t {
    char name[32];
    Entity_t id;
    bool is_filled;
    bool is_active;
} Tag_t;
typedef struct Tags_ht_t {
    Tag_t per_tag[MAX_TAGS_HT_LENGTH];
    Tag_t per_entity[MAX_TAGS_HT_LENGTH];
    int per_tag_load;
    int per_entity_load;
} Tags_ht_t;

typedef struct Group_t {
    char name[32];
    Entities_t ids;
    bool is_filled;
    bool is_active;
} Group_t;
typedef struct RGroup_t {
    char *names[32];
    Entity_t id;
    bool is_filled;
    bool is_active;
} RGroup_t;
typedef struct Groups_ht_t {
    Group_t per_group[MAX_GROUPS_HT_LENGTH];
    RGroup_t per_entity[MAX_GROUPS_HT_LENGTH];
    int per_group_load;
    int per_entity_load;
} Groups_ht_t;

typedef struct World_t {
    Entity_t biggest_entity_id;
    Entities_t entts_to_add;
    Entities_t entts_to_kill;
    Entities_t  entts_free_ids;
    Signature_t *signatures;
    long signatures_len;

    Tags_ht_t tags;
    Groups_ht_t groups;

    ComponentPool_t comp_pools[MAX_COMPONENTS];
    System_t systems[MAX_SYSTEMS];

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
void world_remove_component_from_entity(World_t *world, Entity_t id, int comp_type);
bool world_entity_has_component(World_t *world, Entity_t id, int comp_type);

void world_remove_system(World_t *world, int system_to_remove);
bool world_has_system(World_t *world, int system_to_check);
void world_update(World_t *world);


void world_tag_entity(Tags_ht_t *tags_table, char tag_name[32], Entity_t id);
bool world_entity_has_tag(Tags_ht_t *tags_table, char tag_name[32], Entity_t id);
void world_remove_tag_from_entity(Tags_ht_t *tags_table, char tag_name[32], Entity_t id);
Entity_t world_get_tagged_entity(Tags_ht_t *tags_table, char tag_name[32]);

void world_group_entity(Groups_ht_t *groups_table, char group_name[32], Entity_t id);
bool world_entity_has_group(Groups_ht_t *groups_table, char group_name[32], Entity_t id);
void world_remove_group(Groups_ht_t *groups_table, char group_name[32]);
void world_remove_entity_from_group(Groups_ht_t *groups_table, char group_name[32], Entity_t id);
Entities_t world_get_grouped_entities(Groups_ht_t *groups_table, char group_name[32]);

// world_remove_all_tag_from_entity(world->tags, id);
// world_remove_entity_from_all_group(world->groups, id);
// TODO: remove all tags and all groups an entity has
