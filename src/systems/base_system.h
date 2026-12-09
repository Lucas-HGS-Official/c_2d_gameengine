#pragma once

#include "ECS.h"

#define SYSTEM_GET_COMP(world, comp_type, entt_id) \
    world_get_component_of_entity(world, entt_id, comp_type)
