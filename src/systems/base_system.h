#pragma once


#define SYSTEM_GET_COMP(world, comp_type, entt_id) \
    world->comp_pools_arr[comp_type].get_comp(&world->comp_pools_arr[comp_type], entt_id)
