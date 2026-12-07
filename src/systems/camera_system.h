#pragma once

#include "ECS.h"


System_t init_camera_system(void);
void camera_system_update(System_t *camera_system, World_t *world);
