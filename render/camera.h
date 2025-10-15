#ifndef CAMERA_H
#define CAMERA_H

#include <stdbool.h>
#include "physics.h"

typedef struct Camera {
	float offset_x;
	float offset_y;
	float x;
	float y;
	float fx;
	float fy;
	float tolerance_x;
	float tolerance_y;
	bool tracking;
} Camera;

void update_camera(Camera* camera, PhysicsObject player, Time time);

#endif
