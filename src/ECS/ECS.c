#include "ECS.h"

#include <stdarg.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <raylib.h>
#include "bitmap_macros/bitmap_macros.h"
#include "log_dot_c/log.h"


#define SLOTS_TO_ADD 100


void destroy_entities(Entities_t *entity);

void entities_add_entity(Entities_t *entity, int16_t id);
void entities_remove_entity(Entities_t *entity, int16_t id);


System_t *system_create_system(void);
void destroy_system(System_t *system);

void system_add_entity(System_t *system, int16_t entity_id);
void system_remove_entity(System_t *system, int16_t entity_id);


ComponentPool_t *comp_pool_create_pool(void);
void destroy_pool_data(ComponentPool_t *pool);
void destroy_pool(ComponentPool_t *pool);

static void comp_pool_resize_pool(ComponentPool_t *component_pool, int16_t size_to_add);
static void comp_pool_set_comp(ComponentPool_t *component_pool, int16_t entt_id, void *comp);
static void *comp_pool_get_comp(ComponentPool_t *component_pool, int16_t entt_id);
static void comp_pool_remove_from_comp(ComponentPool_t *component_pool, int16_t entt_id);


void world_add_entity_to_systems(World_t *world, int16_t entt_id);
void world_remove_entity_from_systems(World_t *world, int16_t entt_id);


// Allocates memory for the entities
Entities_t init_entities(void) {
    Entities_t new_ent = {0};
    new_ent.is_enttities_initialized = true;
    log_info("entities initialized");

    return new_ent;
}
// Frees memory for the entities
void destroy_entities(Entities_t *entity) {
    if (!entity->is_enttities_initialized) {
        log_error("entities not initialized");

        return;
    }
    if (entity->length>0) {
        MemFree(entity->id_list);
    }

    return;
}
void entities_add_entity(Entities_t *entity, int16_t id) {
    for (int16_t i=0; i<entity->length; i++) {
        if (entity->id_list[i] < 0) {
            entity->id_list[i] = id;

            return;
        }
    }
    int16_t ids_len = entity->length;
    entity->id_list = MemRealloc(entity->id_list, sizeof(int16_t)*(ids_len+1));
    entity->id_list[ids_len] = id;
    entity->length++;
    // log_info("entity %i added", id);

    return;
}
void entities_remove_entity(Entities_t *entity, int16_t id) {
    for (int16_t i=0; i<entity->length; i++) {
        if (entity->id_list[i] == id) {
            entity->id_list[i] = entity->id_list[entity->length-1];
            entity->length--;

            if (i == entity->length-1) {
                entity->length--;
            }
            // log_info("entity %i removed", id);
        }
    }

    return;
}


// Allocates memory for the system
System_t *system_create_system(void) {
    System_t *new_system = MemAlloc(sizeof(System_t));

    for (int i=0; i<BITSLOT(MAX_COMPONENTS); i++) {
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
void system_add_entity(System_t *system, int16_t entity_id) {

    // log_info("adding entity %i to system", entity_id);
    entities_add_entity(&system->entities, entity_id);

    return;
}
void system_remove_entity(System_t *system, int16_t entity_id) {

    // log_info("removing entity %i to system", entity_id);
    entities_remove_entity(&system->entities, entity_id);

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
void destroy_pool_data(ComponentPool_t *pool) {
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

void comp_pool_resize_pool(ComponentPool_t *component_pool, int16_t size_to_add) {
    log_info("re-sizing %s component pool", "camera");
    int16_t old_length = component_pool->length;
    int16_t new_size = old_length + size_to_add;
    size_t new_memory_size = component_pool->data_type_size * new_size;
    component_pool->data = MemRealloc(component_pool->data, new_memory_size);
    component_pool->length = new_size;
    for (int i=old_length; i<component_pool->length; i++) {
        comp_pool_remove_from_comp(component_pool, i);
    }
    component_pool->length = new_size;

    return;
}
void comp_pool_set_comp(ComponentPool_t *component_pool, int16_t entt_id, void *component) {
    if (entt_id >= component_pool->length) {
        comp_pool_resize_pool(component_pool, entt_id+SLOTS_TO_ADD);
    }
    unsigned char *comp = comp_pool_get_comp(component_pool, entt_id);
    unsigned char *new_comp = component;
    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=new_comp[i];
    }

    return;
}
void *comp_pool_get_comp(ComponentPool_t *component_pool, int16_t entt_id) {

    return (component_pool->data + (entt_id * component_pool->data_type_size));
}
void comp_pool_remove_from_comp(ComponentPool_t *component_pool, int16_t entt_id) {
    unsigned char *comp = comp_pool_get_comp(component_pool, entt_id);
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

    for (int i=0; i<world->systems_size; i++) {
        destroy_entities(&world->systems[i].entities);
    }
    // MemFree(world->systems);
    for (int i=0; i<world->comp_pools_size; i++) {
        destroy_pool_data(&world->comp_pools[i]);
    }
    // MemFree(world->comp_pools);

    if (world->signatures_len != 0) {
        MemFree(world->signatures);
        log_info("freed component signatures in the world");
    }
    MemFree(world);
    log_info("freed world");

    return;
}

// int world_create_new_comp_pool(World_t *world, ComponentPool_t (*init_comp_pool_func)(void), int16_t comp_pool_id) {
//     if (comp_pool_id < world->comp_pools_size && comp_pool_id > 0) {
//         world->comp_pools[comp_pool_id] = init_comp_pool_func();
//
//         return comp_pool_id;
//     }
//     if (comp_pool_id > world->comp_pools_size) {
//         world->comp_pools_size = comp_pool_id;
//     }
//     size_t new_size = sizeof(ComponentPool_t)*(world->comp_pools_size+1);
//     world->comp_pools = MemRealloc(world->comp_pools, new_size);
//     world->comp_pools[world->comp_pools_size] = init_comp_pool_func();
//     world->comp_pools_size++;
//
//     return world->comp_pools_size-1;
// }
// int world_create_new_system(World_t *world, System_t (*init_system_func)(void), int16_t system_id) {
//     if (system_id < world->systems_size && system_id > 0) {
//         world->systems[system_id] = init_system_func();
//
//         return system_id;
//     }
//
//     if (system_id > world->systems_size) {
//         world->systems_size = system_id;
//     }
//     size_t new_size = sizeof(System_t)*(world->systems_size+1);
//     world->systems = MemRealloc(world->systems, new_size);
//     world->systems[world->systems_size] = init_system_func();
//     world->systems_size++;
//
//     return world->systems_size-1;
// }

int16_t world_create_entity(World_t *world) {
    Entities_t *free_ids = &world->entts_free_ids;
    int16_t entity_id=0;
    if (free_ids->length <= 0) {
        entity_id = world->biggest_entity_id;
        world->biggest_entity_id++;
    } else {
        entity_id = free_ids->id_list[free_ids->length-1];
        entities_remove_entity(free_ids, entity_id);
    }

    while (entity_id >= world->signatures_len) {
        Signature_t new_signature = {0};

        int16_t current_len = world->signatures_len;
        world->signatures = MemRealloc(world->signatures, sizeof(Signature_t)*(current_len+1));
        world->signatures[current_len] = new_signature;
        world->signatures_len++;
    }
    entities_add_entity(&world->entts_to_add, entity_id);

    return entity_id;
}
void world_kill_entity(World_t *world, int16_t entt_id) {
    entities_add_entity(&world->entts_to_kill, entt_id);

    return;
}
void world_set_component_to_entity(World_t *world, int16_t entt_id, int comp_type, void *comp) {
    if (entt_id >= world->signatures_len) {
        log_info("no space for new signature");

        return;
    }
    BITSET(world->signatures[entt_id].signature, comp_type);
    comp_pool_set_comp(&world->comp_pools[comp_type], entt_id, comp);

    return;
}
void *world_get_component_of_entity(World_t *world, int16_t entt_id, int comp_type) {
    if (entt_id == -1) {
        return NULL;
    }

    Signature_t entt_signature = world->signatures[entt_id];
    if (BITTEST(entt_signature.signature, comp_type)) {
        ComponentPool_t *comp_pool = &world->comp_pools[comp_type];
        return comp_pool_get_comp(comp_pool, entt_id);
    }

    return NULL;
}
void world_remove_component_from_entity(World_t *world, int16_t entt_id, int comp_type) {
    log_info("removing %i component from entity %i", comp_type, entt_id);

    BITCLEAR(world->signatures[entt_id].signature, comp_type);
    ComponentPool_t *comp_pool = &world->comp_pools[comp_type];
    comp_pool_remove_from_comp(comp_pool, entt_id);

    return;
}
bool world_entity_has_component(World_t *world, int16_t entt_id, int comp_type) {
    log_info("testing component %i for entity %i", comp_type, entt_id);

    return BITTEST(world->signatures[entt_id].signature, comp_type);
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
void world_add_entity_to_systems(World_t *world, int16_t entt_id) {
    // log_info("adding entity %i to systems", entt_id);
    for (int i=0; i<world->systems_size; i++) {
        if (!world_has_system(world, i)) {
            continue;
        }
        Signature_t system_required_signature = world->systems[i].requirement;
        Signature_t entity_signature = world->signatures[entt_id];

        bool is_entt_added_to_sys = false;

        for (int16_t j=0; j<MAX_COMPONENTS; j++) {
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
            system_add_entity(&world->systems[i], entt_id);
            // log_info("entity %i added to system %i", entt_id, i);
        }
    }

    return;
}
void world_remove_entity_from_systems(World_t *world, int16_t entt_id) {
    log_info("removing entity %i from systems", entt_id);
    for (int i=0; i<world->systems_size; i++) {
        if (!world_has_system(world, i)) {
            continue;
        }
        system_remove_entity(&world->systems[i], entt_id);
    }

    return;
}
void world_update(World_t *world) {
    int16_t n_entts_to_add = world->entts_to_add.length;
    for (int16_t i=0; i<n_entts_to_add; i++) {
        int16_t entt_id = world->entts_to_add.id_list[i];
        if (entt_id == -1) {
            continue;
        } else {
            world_add_entity_to_systems(world, entt_id);
            entities_remove_entity(&world->entts_to_add, entt_id);
        }
    }

    int16_t n_entts_to_kill = world->entts_to_kill.length;
    for (int16_t i=0; i<n_entts_to_kill; i++) {
        int16_t entt_id = world->entts_to_kill.id_list[i];
        if (entt_id == -1) {
            continue;
        } else {
            world_remove_entity_from_systems(world, entt_id);
            entities_remove_entity(&world->entts_to_kill, entt_id);
            entities_add_entity(&world->entts_free_ids, entt_id);

            Signature_t *entt_signature = &world->signatures[entt_id];
            for (int i=0; i<BITNSLOTS(SIGNATURE_SIZE); i++) {
                BITCLEAR(entt_signature->signature, i);
            }
        }
    }

    return;
}
