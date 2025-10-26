#include "camera.h"

void update_camera(Camera* camera, float x, float y, Time time) {
	float camera_x_diff = x - camera->x;
	float camera_y_diff = y - camera->y;
	if (fabs(camera_x_diff) < 0.05) {
		camera->tracking = false;
	}
	if (camera->tracking || fabs(camera_x_diff) > camera->tolerance_x) {
		camera->tracking = true;
		camera->x = camera->x * (1 - camera->fx * time.delta) 
			+ x * camera->fx * time.delta;
	}
	if (fabs(camera_y_diff) > camera->tolerance_y) {
		camera->y = camera->y * (1 - camera->fy * time.delta) 
			+ y * camera->fy * time.delta;
	}
}
