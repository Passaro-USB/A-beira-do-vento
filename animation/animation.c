#include "animation.h"

void update_animation(GameObjects* objects, uint32_t id, Animation animation, Time time, float speed) {
	if (objects->sprite_ids[id] != animation.sprites[objects->animation_index[id]]) {
		objects->animation_index[id] = 0;
		objects->animation_timers[id] = 0.0;
		objects->sprite_ids[id] = animation.sprites[objects->animation_index[id]];
	}
	objects->animation_timers[id] += time.delta * speed;
	if (objects->animation_timers[id] > animation.durations[objects->animation_index[id]] / 1000) {
		objects->animation_timers[id] = 0;
		objects->animation_index[id] = (objects->animation_index[id] + 1) % (animation.count + 1);
		objects->sprite_ids[id] = animation.sprites[objects->animation_index[id]];
	}
}
