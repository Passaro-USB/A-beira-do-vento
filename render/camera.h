#ifndef CAMERA_H
#define CAMERA_H

#include <stdbool.h>
#include "physics.h"

typedef struct Camera {
	float offset_x;
	float offset_y;
	float x;
	float y;
	float f;
	float tolerance_x;
	float tolerance_y;
	float max_distance;
	bool tracking;
} Camera;

void update_camera(Camera* camera, PhysicsObject player, Time time);

#endif
