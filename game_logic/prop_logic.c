#include "prop_logic.h"

void on_player_collision(GameObjects* objects, Collision collision) {
}

void on_trigger_activation(GameObjects* objects, Collision collision) {
	uint32_t target_group = objects->object_groups[collision.b_id];
	for (int i=0; i < objects->space; i++) {
		if (objects->active[i] && objects->object_groups[i] == target_group) {
			switch (objects->object_types[i]) {
				case 1:
					break;
				default:
					break;
			}
		}
	}
}
