#include "camera.h"

void update_camera(Camera* camera, PhysicsObject player, Time time) {
	float camera_x_diff = player.xpos - camera->x;
	float camera_y_diff = player.ypos - camera->y;
	if (fabs(camera_x_diff) < 0.05) {
		camera->tracking = false;
	}
	if (camera->tracking || fabs(camera_x_diff) > camera->tolerance_x) {
		camera->tracking = true;
		camera->x = camera->x * (1 - camera->f * time.delta) 
			+ player.xpos * camera->f * time.delta;
	}
	if (fabs(camera_x_diff) > camera->max_distance) {
		camera_x_diff = (camera->max_distance - fabs(camera_x_diff))
			* (camera_x_diff > 0.0? 1 : -1);
	}
	if (fabs(camera_y_diff) > camera->tolerance_y) {
		camera->y = camera->y * (1 - camera->f * time.delta) 
			+ player.ypos * camera->f * time.delta;
	}
}
