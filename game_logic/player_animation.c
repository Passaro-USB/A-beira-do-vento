#include "player_animation.h"

void update_player_animation(PlayerAnimation* animation, Time* time, 
		GameObjects* objects, uint32_t id, Movement player_movement) {
	if (player_movement.vertical == VERTICAL_ON_GROUND) {
		if (objects->physic_objects[id].xvel < -0.1) {
			objects->transforms[id].xscale = -fabs(objects->transforms[id].xscale);
		} else if (objects->physic_objects[id].xvel > 0.1) {
			objects->transforms[id].xscale = fabs(objects->transforms[id].xscale);
		}
		if (player_movement.horizontal == SLIDE_AND_PAINT) {
			animation->triggered_animation = 6;
		} else if (player_movement.horizontal == HORIZONTAL_NONE) {
			animation->triggered_animation = 0;
		} else {
			animation->triggered_animation = 1;
		}
	} else if (player_movement.horizontal == HORIZONTAL_ON_WALL_RIGHT || player_movement.horizontal == HORIZONTAL_HOLD_WALL_RIGHT) {
		objects->transforms[id].xscale = -fabs(objects->transforms[id].xscale);
		animation->triggered_animation = 7;
	} else if (player_movement.horizontal == HORIZONTAL_ON_WALL_LEFT || player_movement.horizontal == HORIZONTAL_HOLD_WALL_LEFT) {
		objects->transforms[id].xscale = fabs(objects->transforms[id].xscale);
		animation->triggered_animation = 7;
	} else {
		if (objects->physic_objects[id].xvel < -0.1) {
			objects->transforms[id].xscale = -fabs(objects->transforms[id].xscale);
		} else {
			objects->transforms[id].xscale = fabs(objects->transforms[id].xscale);
		}
		if (objects->physic_objects[id].yvel < -0.1) {
			if (player_movement.vertical == FAST_FALL_AND_PAINT) {
				animation->triggered_animation = 5;
			} else if (player_movement.vertical == VERTICAL_FALL) {
				animation->triggered_animation = 4;
			}
		} else if (objects->physic_objects[id].yvel > 0.1) {
			if (player_movement.vertical == JUMP_AND_PAINT) {
				animation->triggered_animation = 6;
			} else if (player_movement.vertical == VERTICAL_FALL) {
				animation->triggered_animation = 4;
			} else if (player_movement.vertical == JUMP) {
				animation->triggered_animation = 2;
			} else if (!player_movement.can_flap && player_movement.vertical == RISE) {
				animation->triggered_animation = 3;
			} else if (player_movement.vertical == RISE) {
				animation->triggered_animation = 2;
			} 
		}
	}

	if (animation->current_animation == 3 || animation->current_animation == 5) {
		if (objects->animation_index[id] == 0) {
			animation->current_animation = animation->triggered_animation;
		}
	} else {
		animation->current_animation = animation->triggered_animation;
	}

	if (animation->current_animation == 1) {
		animation->speed = fabs(objects->physic_objects[id].xvel) * 1.5;
	} else {
		animation->speed = 1;
	}
}
