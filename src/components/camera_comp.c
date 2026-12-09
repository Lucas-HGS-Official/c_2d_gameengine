#include "camera_comp.h"

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include <raylib.h>
#include "log_dot_c/log.h"


#define SLOTS_TO_ADD 100

static void comp_pool_resize_pool(ComponentPool_t *component_pool, int16_t size_to_add);
static void comp_pool_set_comp(ComponentPool_t *component_pool, int16_t entt_id, void *comp);
static void *comp_pool_get_from_comp(ComponentPool_t *component_pool, int16_t entt_id);
static void comp_pool_remove_from_comp(ComponentPool_t *component_pool, int16_t entt_id);

ComponentPool_t init_camera_comp_pool(void) {
    ComponentPool_t component_pool = {0};
    component_pool.data_type_size = sizeof(Camera_Comp_t);
    component_pool.resize = &comp_pool_resize_pool;
    component_pool.set_comp = &comp_pool_set_comp;
    component_pool.get_comp = &comp_pool_get_from_comp;
    component_pool.remove_comp = &comp_pool_remove_from_comp;

    comp_pool_resize_pool(&component_pool, SLOTS_TO_ADD);

    component_pool.is_pool_initialized = true;
    log_info("%s pool initilized", "camera");

    return component_pool;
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
        component_pool->resize(component_pool, entt_id+SLOTS_TO_ADD);
    }
    unsigned char *comp = comp_pool_get_from_comp(component_pool, entt_id);
    unsigned char *new_comp = component;
    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=new_comp[i];
    }

    return;
}
void *comp_pool_get_from_comp(ComponentPool_t *component_pool, int16_t entt_id) {

    return (component_pool->data + (entt_id * component_pool->data_type_size));
}
void comp_pool_remove_from_comp(ComponentPool_t *component_pool, int16_t entt_id) {
    unsigned char *comp = comp_pool_get_from_comp(component_pool, entt_id);
    for (size_t i=0; i<component_pool->data_type_size; i++) {
        comp[i]=0;
    }

    return;
}
