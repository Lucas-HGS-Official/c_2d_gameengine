#include "ECS.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <raylib.h>
#include "bitmap_macros/bitmap_macros.h"
#include "log_dot_c/log.h"


#define SLOTS_TO_ADD 100


static inline void destroy_entities(Entities_t *entities);

static inline void entities_add_entity(Entities_t *entities, Entity_t id);
static inline void entities_remove_entity(Entities_t *entities, Entity_t id);


static inline void system_add_entity(System_t *system, Entity_t id);
static inline void system_remove_entity(System_t *system, Entity_t id);


static inline void destroy_pool_data(ComponentPool_t *pool);

static inline void comp_pool_resize_pool(ComponentPool_t *component_pool, Entity_t size_to_add);
static inline void comp_pool_set_comp(ComponentPool_t *component_pool, Entity_t id, void *comp);
static inline void *comp_pool_get_comp(ComponentPool_t *component_pool, Entity_t id);
static inline void comp_pool_remove_comp(ComponentPool_t *component_pool, Entity_t id);


static inline void world_add_Entity_to_systems(World_t *world, Entity_t id);
static inline void world_remove_entity_from_systems(World_t *world, Entity_t id);


// Allocates memory for the entities
Entities_t init_entities(void) {
    Entities_t new_ent = {0};
    new_ent.is_enttities_initialized = true;
    log_info("entities initialized");

    return new_ent;
}
// Frees memory for the entities
static inline void destroy_entities(Entities_t *entities) {
    if (!entities->is_enttities_initialized) {
        log_error("entities not initialized");

        return;
    }
    if (entities->length>0) {
        MemFree(entities->id_list);
    }

    return;
}
static inline void entities_add_entity(Entities_t *entities, Entity_t id) {
    for (int i=0; i<entities->length; i++) {
        if (entities->id_list[i] < 0) {
            entities->id_list[i] = id;

            return;
        }
    }
    Entity_t ids_len = entities->length;
    entities->id_list = MemRealloc(entities->id_list, sizeof(Entity_t)*(ids_len+1));
    entities->id_list[ids_len] = id;
    entities->length++;
    // log_info("entity %i added", id);

    return;
}
static inline void entities_remove_entity(Entities_t *entities, Entity_t id) {
    for (int i=0; i<entities->length; i++) {
        if (entities->id_list[i] == id) {
            entities->id_list[i] = entities->id_list[entities->length-1];
            entities->length--;

            // log_info("entity %i removed", id);
        }
    }

    return;
}


// Allocates memory for the system
System_t *system_create_system(void) {
    System_t *new_system = MemAlloc(sizeof(System_t));

    for (uint16_t i=0; i<BITSLOT(MAX_COMPONENTS); i++) {
        BITCLEAR(new_system->requirement.signature, i);
    }
    new_system->entities = init_entities();
    log_info("system struct initialized");

    return new_system;
}
// Frees memory for the system
void destroy_system(System_t *system) {
    if (!system->is_system_initialized) {
        log_info("system not initialized");

        return;
    }
    destroy_entities(&system->entities);
    MemFree(system);
    log_info("system freed");

    return;
}
System_t init_system(int n_args, ...) {
    System_t new_system = {0};

    new_system.entities = init_entities();
    new_system.is_system_initialized = true;
    if (n_args <= 0) {
        return new_system;
    }
    va_list va_li;
    va_start(va_li, n_args);
    log_info("system set to require the components:");
    for (int i=0; i<n_args; i++) {
        int comp_bit = va_arg(va_li, int);
        BITSET(new_system.requirement.signature, comp_bit);
        log_info("%i", comp_bit);
    }
    va_end(va_li);

    return new_system;
}
static inline void system_add_entity(System_t *system, Entity_t id) {

    // log_info("adding entity %i to system", id);
    entities_add_entity(&system->entities, id);

    return;
}
static inline void system_remove_entity(System_t *system, Entity_t id) {

    // log_info("removing entity %i to system", id);
    entities_remove_entity(&system->entities, id);

    return;
}

ComponentPool_t init_comp_pool(size_t comp_type_size) {
    ComponentPool_t component_pool = {0};
    component_pool.data_type_size = comp_type_size;

    comp_pool_resize_pool(&component_pool, SLOTS_TO_ADD);

    component_pool.is_pool_initialized = true;
    log_info("%s pool initilized", "camera");

    return component_pool;
}
ComponentPool_t *comp_pool_create_pool(void) {
    ComponentPool_t *new_pool = MemAlloc(sizeof(ComponentPool_t));
    *new_pool = (ComponentPool_t) {0};
    log_info("component pool initialized");

    return new_pool;
}
static inline void destroy_pool_data(ComponentPool_t *pool) {
    if (pool->length != 0) {
        MemFree(pool->data);
    }

    return;
}
void destroy_pool(ComponentPool_t *pool) {
    if (!pool->is_pool_initialized) {
        log_info("component pool not initialized");

        return;
    }
    destroy_pool_data(pool);
    MemFree(pool);
    log_info("freed component pool");

    return;
}

static inline void comp_pool_resize_pool(ComponentPool_t *component_pool, int16_t size_to_add) {
    int16_t old_length = component_pool->length;
    int16_t new_size = old_length + size_to_add;
    size_t new_memory_size = component_pool->data_type_size * new_size;
    component_pool->data = MemRealloc(component_pool->data, new_memory_size);
    component_pool->length = new_size;
    for (int i=old_length; i<component_pool->length; i++) {
        comp_pool_remove_comp(component_pool, i);
    }
    component_pool->length = new_size;

    return;
}
static inline void comp_pool_set_comp(ComponentPool_t *component_pool, Entity_t id, void *component) {
    if (id >= component_pool->length) {
        comp_pool_resize_pool(component_pool, id+SLOTS_TO_ADD);
    }
    uint8_t *comp = comp_pool_get_comp(component_pool, id);
    uint8_t *new_comp = component;
    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=new_comp[i];
    }

    return;
}
static inline void *comp_pool_get_comp(ComponentPool_t *component_pool, Entity_t id) {

    return (component_pool->data + (id * component_pool->data_type_size));
}
static inline void comp_pool_remove_comp(ComponentPool_t *component_pool, Entity_t id) {
    uint8_t *comp = comp_pool_get_comp(component_pool, id);
    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=0;
    }

    return;
}


World_t *world_create_world(void) {
    World_t *new_world = MemAlloc(sizeof(World_t));
    *new_world = (World_t) {0};

    new_world->entts_to_add = init_entities();
    new_world->entts_to_kill = init_entities();
    new_world->entts_free_ids = init_entities();

    new_world->is_world_initialized = true;
    log_info("world initialized");

    return new_world;
}
void destroy_world(World_t *world) {
    if (!world->is_world_initialized) {
        log_info("world not initialized");

        return;
    }

    destroy_entities(&world->entts_to_add);
    destroy_entities(&world->entts_to_kill);
    destroy_entities(&world->entts_free_ids);
    log_info("freed all entities in the world struct");

    // destroy_tags(&world->tags);
    // destroy_groups(&world->groups);
    for (int i=0; i<GROUPS_HT_SIZE; i++) {
        if (!world->groups.per_group[i].is_filled) { continue; }
        destroy_entities(&world->groups.per_group[i].ids);
    }

    for (int i=0; i<MAX_SYSTEMS; i++) {
        if (world->systems[i].is_system_initialized) {
            destroy_entities(&world->systems[i].entities);
        }
    }
    for (int i=0; i<MAX_COMPONENTS; i++) {
        if (world->comp_pools[i].is_pool_initialized) {
            destroy_pool_data(&world->comp_pools[i]);
        }
    }

    if (world->signatures_len != 0) {
        MemFree(world->signatures);
        log_info("freed component signatures in the world");
    }
    MemFree(world);
    log_info("freed world");

    return;
}

Entity_t world_create_entity(World_t *world) {
    Entities_t *free_ids = &world->entts_free_ids;
    Entity_t id=0;
    if (free_ids->length <= 0) {
        id = world->biggest_entity_id;
        world->biggest_entity_id++;
    } else {
        id = free_ids->id_list[free_ids->length-1];
        entities_remove_entity(free_ids, id);
    }

    while (id >= world->signatures_len) {
        Signature_t new_signature = {0};

        int16_t current_len = world->signatures_len;
        world->signatures = MemRealloc(world->signatures, sizeof(Signature_t)*(current_len+1));
        world->signatures[current_len] = new_signature;
        world->signatures_len++;
    }
    entities_add_entity(&world->entts_to_add, id);

    return id;
}
void world_kill_entity(World_t *world, Entity_t id) {
    entities_add_entity(&world->entts_to_kill, id);

    return;
}
void world_set_component_to_entity(World_t *world, Entity_t id, int comp_type, void *comp) {
    if (id >= world->signatures_len) {
        log_info("no space for new signature");

        return;
    }
    BITSET(world->signatures[id].signature, comp_type);
    comp_pool_set_comp(&world->comp_pools[comp_type], id, comp);

    return;
}
void *world_get_component_of_entity(World_t *world, Entity_t id, int comp_type) {
    if (id < 0) { return nullptr; }

    Signature_t entt_signature = world->signatures[id];
    if (BITTEST(entt_signature.signature, comp_type)) {
        ComponentPool_t *comp_pool = &world->comp_pools[comp_type];
        return comp_pool_get_comp(comp_pool, id);
    }

    return nullptr;
}
void world_remove_component_from_entity(World_t *world, Entity_t id, int comp_type) {
    log_info("removing %i component from entity %i", comp_type, id);

    BITCLEAR(world->signatures[id].signature, comp_type);
    ComponentPool_t *comp_pool = &world->comp_pools[comp_type];
    comp_pool_remove_comp(comp_pool, id);

    return;
}
bool world_entity_has_component(World_t *world, Entity_t id, int comp_type) {

    return BITTEST(world->signatures[id].signature, comp_type);
}

void world_remove_system(World_t *world, int system_to_remove) {
    log_info("removing %i system from world");

    world->systems[system_to_remove] = (System_t) {0};

    return;
}
bool world_has_system(World_t *world, int system_to_check) {
    // log_info("testing system %i", system_to_check);

    return world->systems[system_to_check].is_system_initialized;
}
static inline void world_add_Entity_to_systems(World_t *world, Entity_t id) {
    // log_info("adding entity %i to systems", id);
    for (int i=0; i<MAX_SYSTEMS; i++) {
        if (!world_has_system(world, i)) {
            continue;
        }
        Signature_t system_required_signature = world->systems[i].requirement;
        Signature_t entity_signature = world->signatures[id];

        bool is_entt_added_to_sys = false;

        for (long j=0; j<MAX_COMPONENTS; j++) {
            bool is_component_required_in_sys = BITTEST(system_required_signature.signature, j);
            bool is_component_turned_on_in_entt = BITTEST(entity_signature.signature, j);

            if (!is_component_required_in_sys) {
                continue;
            } else if (is_component_required_in_sys && is_component_turned_on_in_entt) {
                is_entt_added_to_sys = true;
            } else {
                is_entt_added_to_sys = false;
                break;
            }
        }
        if (is_entt_added_to_sys) {
            system_add_entity(&world->systems[i], id);
            // log_info("entity %i added to system %i", id, i);
        }
    }

    return;
}
static inline void world_remove_entity_from_systems(World_t *world, Entity_t id) {
    for (int i=0; i<MAX_SYSTEMS; i++) {
        if (!world_has_system(world, i)) {
            continue;
        }
        system_remove_entity(&world->systems[i], id);
    }

    return;
}
void world_update(World_t *world) {
    int n_entts_to_add = world->entts_to_add.length;
    for (int i=0; i<n_entts_to_add; i++) {
        Entity_t id = world->entts_to_add.id_list[i];
        if (id == -1) {
            continue;
        } else {
            world_add_Entity_to_systems(world, id);
            entities_remove_entity(&world->entts_to_add, id);
        }
    }

    int n_entts_to_kill = world->entts_to_kill.length;
    for (int i=0; i<n_entts_to_kill; i++) {
        Entity_t id = world->entts_to_kill.id_list[i];
        if (id < 0) {
            continue;
        } else {
            world_remove_entity_from_systems(world, id);
            entities_remove_entity(&world->entts_to_kill, id);
            entities_add_entity(&world->entts_free_ids, id);

            Signature_t *entt_signature = &world->signatures[id];
            for (uint16_t i=0; i<BITNSLOTS(SIGNATURE_SIZE); i++) {
                BITCLEAR(entt_signature->signature, i);
            }

            // world_remove_tag_from_entity(&world->tags, id);
            // RGroup_t *rgroup = world_get_entity_groups(&world->groups, id);
            // for (int i=0; i<rgroup->names_len; i++) {
            //     world_remove_entity_from_group(&world->groups, rgroup->names[i], id);
            // }
            // rgroup->is_active = false;
        }
    }

    return;
}


static inline uint16_t _hash_key(void *key, size_t key_len, size_t table_size) {
    uint16_t hash=ComputeCRC32((unsigned char*)key, key_len);
    int index = (int)hash%table_size;

    return index;
}


static inline int _find_pertag_tag(Tags_ht_t *tags_table, Name_t tag_name, bool should_slot_be_empty) {
    int index = _hash_key(tag_name, sizeof(Name_t), TAGS_HT_SIZE);
    Tag_t *tags = tags_table->per_tag;

    for (int i=index; i<TAGS_HT_SIZE; i++) {
        if (should_slot_be_empty) {
            if (tags[i].is_filled) { continue; }
        } else if (!should_slot_be_empty) {
            if (!tags[i].is_active || !TextIsEqual(tags[i].name, tag_name)) {
                continue;
            }
        }

        return i;
    }
    for (int i=0; i<index; i++) {
        if (should_slot_be_empty) {
            if (tags[i].is_filled) { continue; }
        } else if (!should_slot_be_empty) {
            if (!tags[i].is_active || !TextIsEqual(tags[i].name, tag_name)) {
                continue;
            }
        }

        return i;
    }
    log_error("tags hash-table completely filled");

    return -1;
}

static inline int _find_perid_tag(Tags_ht_t *tags_table, Entity_t id, bool should_slot_be_empty) {
    int index = _hash_key(&id, sizeof(Entity_t), TAGS_HT_SIZE);
    Tag_t *tags = tags_table->per_entity;

    for (int i=index; i<TAGS_HT_SIZE; i++) {
        if (should_slot_be_empty) {
            if (tags[i].is_filled) { continue; }
        } else if (!should_slot_be_empty) {
            if (!tags[i].is_active || tags[i].id == id) {
                continue;
            }
        }

        return i;
    }
    for (int i=0; i<index; i++) {
        if (should_slot_be_empty) {
            if (tags[i].is_filled) { continue; }
        } else if (!should_slot_be_empty) {
            if (!tags[i].is_active || tags[i].id == id) {
                continue;
            }
        }

        return i;
    }
    log_error("tags id hash-table completely filled");

    return -1;
}

void world_tag_entity(Tags_ht_t *tags_table, Name_t tag_name, Entity_t id) {
    int pertag_index = _find_pertag_tag(tags_table, tag_name, true);
    int perid_index = _find_perid_tag(tags_table, id, true);
    if (pertag_index<0 || perid_index<0) {
        return;
    }
    Tag_t new_tag = {
        .is_filled=true,
        .is_active=true,
        .id=id,
    };
    TextCopy(new_tag.name, tag_name);
    tags_table->per_tag[pertag_index] = new_tag;
    tags_table->per_tag_load++;

    return;
}
bool world_entity_has_tag(Tags_ht_t *tags_table, Name_t tag_name, Entity_t id) {
    int index = _find_perid_tag(tags_table, id, false);
    if (index<0) {
        return false;
    }
    Tag_t *tag = &tags_table->per_tag[index];
    if (TextIsEqual(tag->name, tag_name)) { return true; }

    return false;
}
void world_remove_tag_from_entity(Tags_ht_t *tags_table, Entity_t id) {
    int perid_index = _find_perid_tag(tags_table, id, false);
    Name_t tag_name = {0};
    TextCopy(tag_name, tags_table->per_entity[perid_index].name);
    int pertag_index = _find_pertag_tag(tags_table, tag_name, false);
    if (pertag_index<0 || perid_index<0) {
        return;
    }
    Tag_t *tag_per_tag = &tags_table->per_tag[pertag_index];
    if (tag_per_tag->id == id) {
        tag_per_tag->is_active = false;
    }
    Tag_t *tag_per_id = &tags_table->per_entity[perid_index];
    if (tag_per_id->id == id) {
        tag_per_id->is_active = false;
    }

    return;
}
Entity_t world_get_tagged_entity(Tags_ht_t *tags_table, Name_t tag_name) {
    int index = _find_pertag_tag(tags_table, tag_name, false);
    if (index<0) {
        return -1;
    }
    Tag_t *tag = &tags_table->per_tag[index];

    return tag->id;
}


static inline int _find_pergroup_group(Groups_ht_t *groups_table, Name_t group_name, bool can_slot_be_empty) {
    int index = _hash_key(group_name, sizeof(Name_t), GROUPS_HT_SIZE);
    Group_t *groups = groups_table->per_group;

    for (int i=index; i<GROUPS_HT_SIZE; i++) {
        if (can_slot_be_empty) {
            if (!groups[i].is_filled) { return i; }
        }

        bool is_name_equal = TextIsEqual(groups[index].name, group_name);
        if (!groups[i].is_active || !is_name_equal) { continue; }

        return i;
    }
    for (int i=0; i<index; i++) {
        if (can_slot_be_empty) {
            if (!groups[i].is_filled) { return i; }
        }

        bool is_name_equal = TextIsEqual(groups[index].name, group_name);
        if (!groups[i].is_active || !is_name_equal) { continue; }

        return i;
    }
    log_error("group hash-table completely filled");

    return -1;
}
static inline int _find_perid_group(Groups_ht_t *groups_table, Entity_t id, bool can_slot_be_empty) {
    int index = _hash_key(&id, sizeof(Entity_t), GROUPS_HT_SIZE);
    RGroup_t *groups = groups_table->per_entity;

    for (int i=index; i<GROUPS_HT_SIZE; i++) {
        if (can_slot_be_empty) {
            if (!groups[i].is_filled) { return i; }
        }

        bool is_id_equal = groups[index].id == id;
        if (!groups[i].is_active || !is_id_equal) { continue; }

        return i;
    }
    for (int i=0; i<index; i++) {
        if (can_slot_be_empty) {
            if (!groups[i].is_filled) { return i; }
        }

        bool is_id_equal = groups[index].id == id;
        if (!groups[i].is_active || !is_id_equal) { continue; }

        return i;
    }
    log_error("group hash-table completely filled");

    return -1;
}

void world_group_entity(Groups_ht_t *groups_table, Name_t group_name, Entity_t id) {
    int pergroup_index = _find_pergroup_group(groups_table, group_name, true);
    int perid_index = _find_perid_group(groups_table, id, true);
    if (pergroup_index<0) {
        return;
    }
    Group_t *per_group = groups_table->per_group;
    if (!per_group[pergroup_index].is_filled) {
        per_group[pergroup_index] = (Group_t) {
            .is_filled=true,
            .is_active=true,
        };
        TextCopy(per_group[pergroup_index].name, group_name);
        groups_table->per_group_load++;
    }
    entities_add_entity(&per_group[pergroup_index].ids, id);

    RGroup_t *per_id = groups_table->per_entity;
    if (!per_id[perid_index].is_filled) {
        per_id[perid_index] = (RGroup_t) {
            .is_filled=true,
            .is_active=true,
            .id=id,
        };
    }
    Name_t *name = &per_id[perid_index].names[per_id[perid_index].names_len];
    TextCopy(*name, group_name);
    per_id[perid_index].names_len++;

    return;
}
bool world_entity_has_group(Groups_ht_t *groups_table, Name_t group_name, Entity_t id) {
    int index = _find_perid_group(groups_table, id, false);
    if (index<0) {
        return false;
    }
    RGroup_t *group = &groups_table->per_entity[index];
    for (int i=0; i<group->names_len; i++) {
        if (TextIsEqual(group->names[i], group_name)) { return true; }
    }

    return false;
}
void world_remove_group(Groups_ht_t *groups_table, Name_t group_name) {
    int pergroup_index = _find_pergroup_group(groups_table, group_name, false);
    if (pergroup_index<0) {
        return;
    }
    Group_t *group = &groups_table->per_group[pergroup_index];
    for (int i=0; i<group->ids.length; i++) {
        Entity_t id = group->ids.id_list[i];
        if (id<0) { continue; }

        int perid_index = _find_perid_group(groups_table, id, false);
        if (perid_index<0) { continue; }
        RGroup_t *rgroup = &groups_table->per_entity[perid_index];

        for (int j=0; j<rgroup->names_len; j++) {
            if (!TextIsEqual(rgroup->names[j], group_name)) { continue; }

            rgroup->names_len--;
            TextCopy(rgroup->names[j], rgroup->names[rgroup->names_len]);
        }
    }

    group->is_active = false;

    return;
}
void world_remove_entity_from_group(Groups_ht_t *groups_table, Name_t group_name, Entity_t id) {
    int pergroup_index = _find_pergroup_group(groups_table, group_name, false);
    int perid_index = _find_perid_group(groups_table, id, false);
    if (pergroup_index<0 || perid_index<0) {
        return;
    }
    Group_t *group = &groups_table->per_group[pergroup_index];
    RGroup_t *rgroup = &groups_table->per_entity[perid_index];
    if (!group->is_active || !rgroup->is_active) {
        return;
    }
    for (int i=0; i<group->ids.length; i++) {
        if (group->ids.id_list[i] == id) {
            entities_remove_entity(&group->ids, id);
        }
    }
    for (int j=0; j<rgroup->names_len; j++) {
        if (!TextIsEqual(rgroup->names[j], group_name)) { continue; }

        rgroup->names_len--;
        TextCopy(rgroup->names[j], rgroup->names[rgroup->names_len]);
    }

    return;
}
Entities_t world_get_grouped_entities(Groups_ht_t *groups_table, Name_t group_name) {
    int index = _find_pergroup_group(groups_table, group_name, false);
    if (index<0) {
        return (Entities_t) {0};
    }
    Group_t *group = &groups_table->per_group[index];
    if (group->is_active) {
        return group->ids;
    }

    return (Entities_t) {0};
}
RGroup_t *world_get_entity_groups(Groups_ht_t *groups_table, Entity_t id) {
    int index = _find_perid_group(groups_table, id, false);
    if (groups_table->per_entity[index].id == id) {
        return &groups_table->per_entity[index];
    }

    return (RGroup_t*) nullptr;
}
