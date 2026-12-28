#include "ECS.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <raylib.h>
#include "bitmap_macros/bitmap_macros.h"
#include "log_dot_c/log.h"
#include "stb_libs/stb_ds.h"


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

    for (uint16_t i=0; i<MAX_COMPONENTS; i++) {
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


////////////////////////////////////////////////////////////////////////////////
// Component pools
ComponentPool_t init_comp_pool(size_t comp_type_size) {
    ComponentPool_t component_pool = {0};
    component_pool.data_type_size = comp_type_size;

    comp_pool_resize_pool(&component_pool, SLOTS_TO_ADD);

    hmdefault(component_pool.by_id, -1);
    hmdefault(component_pool.by_index, -1);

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
    if (pool->capacity != 0) {
        MemFree(pool->data);
    }
    hmfree(pool->by_id);
    // hmfree(pool->by_index);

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
    int16_t old_length = component_pool->capacity;
    int16_t new_size = old_length + size_to_add;
    size_t new_memory_size = component_pool->data_type_size * new_size;
    component_pool->data = MemRealloc(component_pool->data, new_memory_size);
    component_pool->capacity = new_size;

    return;
}
static inline void comp_pool_set_comp(ComponentPool_t *component_pool, Entity_t id, void *component) {
    if (component_pool->length >= component_pool->capacity) {
        comp_pool_resize_pool(component_pool, SLOTS_TO_ADD);
    }

    uint8_t *comp = comp_pool_get_comp(component_pool, id);
    int16_t index = hmget(component_pool->by_id, id);
    if (comp == nullptr) {
        index = component_pool->length;
        comp=(component_pool->data + (index * component_pool->data_type_size));
        component_pool->length++;

        hmput(component_pool->by_id, id, index);
        hmput(component_pool->by_index, index, id);
    }

    uint8_t *new_comp = component;

    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=new_comp[i];
    }

    return;
}
static inline void *comp_pool_get_comp(ComponentPool_t *component_pool, Entity_t id) {
    int16_t index = hmget(component_pool->by_id, id);
    if (index<0) { return nullptr; }

    return (component_pool->data + (index * component_pool->data_type_size));
}
static inline void comp_pool_remove_comp(ComponentPool_t *component_pool, Entity_t id) {
    if (component_pool->length<=0) { return; }

    Entity_t index_of_last = component_pool->length-1;
    int16_t id_of_last = hmget(component_pool->by_index, index_of_last);

    uint8_t *comp_to_del = comp_pool_get_comp(component_pool, id);
    uint8_t *last_comp = comp_pool_get_comp(component_pool, id_of_last);

    // for debugging -------------------------------------------------------
    if (last_comp == nullptr) {
        log_info("---%i - %i", component_pool->length, index_of_last);
        int index_dubug = component_pool->length;
        uint8_t *test_comp=nullptr;
        while (test_comp==nullptr) {
            index_dubug--;
            Entity_t id_debug=hmget(component_pool->by_index, index_dubug);

            test_comp=comp_pool_get_comp(component_pool, id_debug);
            log_info("---%i - %i", component_pool->length, index_dubug);
        }
        if (test_comp) {
            log_info("---- %i", index_dubug);
        }
    }

    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp_to_del[i]=last_comp[i];
        last_comp[i]=0;
    }

    int16_t index_to_change = hmget(component_pool->by_id, id);
    hmdel(component_pool->by_id, id);
    hmdel(component_pool->by_index, index_to_change);

    hmdel(component_pool->by_id, id_of_last);
    hmdel(component_pool->by_index, index_of_last);

    hmput(component_pool->by_id, id_of_last, index_to_change);
    hmput(component_pool->by_index, index_to_change, id_of_last);

    component_pool->length--;

    return;
}
////////////////////////////////////////////////////////////////////////////////


World_t *world_create_world(void) {
    World_t *new_world = MemAlloc(sizeof(World_t));
    *new_world = (World_t) {0};

    new_world->entts_to_add = init_entities();
    new_world->entts_to_kill = init_entities();
    new_world->entts_free_ids = init_entities();

    hmdefault(new_world->Tags.by_name, -1);
    hmdefault(new_world->Tags.by_id, (Name_t) {.str=""});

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

    hmfree(world->Tags.by_id);
    hmfree(world->Tags.by_name);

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
    // log_info("pool: %i, length: %i", comp_type, world->comp_pools[comp_type].length);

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
void world_get_entity_comps_for_system(World_t *world, System_t *system, Entity_t id, void *comps[MAX_COMPONENTS]) {
    Signature_t requirement=system->requirement;
    for (int i=0; i<MAX_COMPONENTS; i++) {
        if (!BITTEST(requirement.signature, i)) { continue; }
        comps[i]=world_get_component_of_entity(world, id, i);
    }

    return;
}
void world_remove_component_from_entity(World_t *world, Entity_t id, int comp_type) {
    BITCLEAR(world->signatures[id].signature, comp_type);
    ComponentPool_t *comp_pool = &world->comp_pools[comp_type];
    comp_pool_remove_comp(comp_pool, id);

    // log_info("type %i component was removed from entity %i", comp_type, id);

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
        if (!world_has_system(world, i)) { continue; }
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
        if (!world_has_system(world, i)) { continue; }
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
        if (id < 0) { continue; }
        world_remove_entity_from_systems(world, id);
        entities_remove_entity(&world->entts_to_kill, id);
        entities_add_entity(&world->entts_free_ids, id);

        Signature_t *entt_signature = &world->signatures[id];

        for (uint16_t j=0; j<MAX_COMPONENTS; j++) {
            if(BITTEST(entt_signature->signature, j)){
                // world_test_comp_pool(world, j);
                world_remove_component_from_entity(world, id, j);
            }
        }

        remove_entity_tag(&world->Tags, id);
    }

    return;
}

////////////////////////////////////////////////////////////////////////////////
// Tag management
void tag_entity(Tags_HT_t *tags, Entity_t id, char *name_str) {
    Name_t name = {0};
    TextCopy(name.str, name_str);

    if (has_tag(tags, id, name_str)) { return; }

    hmput(tags->by_name, name, id);
    hmput(tags->by_id, id, name);

    return;
}
bool has_tag(Tags_HT_t *tags, Entity_t id, char *name_str) {
    Name_t name=hmget(tags->by_id, id);
    if (TextIsEqual(name.str, name_str)) { return true; }

    return false;
}
Entity_t get_tagged_entity(Tags_HT_t *tags, char *name_str) {
    Name_t name = {0};
    TextCopy(name.str, name_str);
    return hmget(tags->by_name, name);
}
Name_t get_entity_tag(Tags_HT_t *tags, Entity_t id) {

    return hmget(tags->by_id, id);
}
void remove_entity_tag(Tags_HT_t *tags, Entity_t id) {
    Name_t name=get_entity_tag(tags, id);
    hmdel(tags->by_id, id);
    if (TextIsEqual(name.str, "")) { return; }
    hmdel(tags->by_name, name);

    return;
}

// ////////////////////////////////////////////////////////////////////////////////
// // Group management
// TODO: Groups
// void group_entity(Entity_t id, char *name_str);
// bool has_group(Entity_t id, char *name_str);
// Entities_t get_grouped_entities(char *name_str);
// void remove_entity_group(Entity_t entity);
