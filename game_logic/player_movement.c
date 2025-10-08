#include "player_movement.h"

Movement read_current_movement(Time time, PhysicsObject player, PlayerInput input, PlayerInputTimers timers) {
	Movement movement = {0};
	if (player.downward_collision) {
		if (!input.key_a && input.key_d && read_timer(&time, timers.key_d_last_released) < 2.0) {
			movement.horizontal = WALK_RIGHT;
		} else if (!input.key_a && input.key_d && read_timer(&time, timers.key_d_last_released) > 2.0) {
			movement.horizontal = RUN_RIGHT;
		} 

		if (!input.key_d && input.key_a && read_timer(&time, timers.key_a_last_released) < 2.0) {
			movement.horizontal = WALK_LEFT;
		} else if (!input.key_d && input.key_a && read_timer(&time, timers.key_a_last_released) > 2.0) {
			movement.horizontal = RUN_LEFT;
		} 

		if (input.key_s) {
			movement.horizontal = SLIDE_AND_PAINT;
		}

		if (input.key_space) {
			if (input.key_s) {
				movement.vertical = JUMP_AND_PAINT;
			} else {
				movement.vertical = JUMP;
			}
		}
	} else if (player.left_collision) {
		if (input.key_space) {
			movement.vertical = WALL_JUMP_RIGHT;
		}
	} else if (player.right_collision) {
		if (input.key_space) {
			movement.vertical = WALL_JUMP_LEFT;
		}
	}  else {
		 
		if (input.key_space) {
			movement.vertical = FLAP;
		} else if (input.key_s) {
			movement.vertical = FAST_FALL_AND_PAINT;
		}

		if (!input.key_a && input.key_d) {
			movement.horizontal = AIR_CONTROL_RIGHT;
		} else if (!input.key_d && input.key_a) {
			movement.horizontal = AIR_CONTROL_LEFT;
		}  else {
			movement.horizontal = HORIZONTAL_AIR_NONE;
		}
	}
	return movement;
}

void apply_movement(Time time, PhysicsObject* player, Movement movement) {
	switch (movement.horizontal) {
		case HORIZONTAL_NONE:
			player->xacc = -5.4 * (player->xvel > 0.0? 1 : -1);
			break;
		case HORIZONTAL_AIR_NONE:
			player->xvel = fmin(player->xvel, 1.6);
			player->xacc = 0.0;
			break;
		case AIR_CONTROL_RIGHT:
			player->xacc = 1.2;
			player->xvel = fmin(player->xvel, 1.6);
			break;
		case AIR_CONTROL_LEFT:
			player->xacc = -1.2;
			player->xvel = fmax(player->xvel, -1.6);
			break;
		case WALK_RIGHT:
			player->xacc = 5.4;
			player->xvel = fmin(player->xvel, 1.2);
			break;
		case WALK_LEFT:
			player->xacc = -5.4;
			player->xvel = fmax(player->xvel, -1.2);
			break;
		case RUN_RIGHT:
			player->xacc = 5.4;
			player->xvel = fmin(player->xvel, 1.8);
			break;
		case RUN_LEFT:
			player->xacc = -5.4;
			player->xvel = fmax(player->xvel, -1.8);
			break;
		case SLIDE_AND_PAINT:
			player->xacc = 0.0;
			break;
	}

	switch (movement.vertical) {
		case VERTICAL_NONE:
			player->yacc = -1.5;
			break;
		case JUMP_AND_PAINT:
			player->yvel = 0.5;
			break;
		case JUMP:
			player->yacc = -0.9;
			player->yvel = 1.0;
			break;
		case WALL_JUMP_RIGHT:
			player->yacc = -0.8;
			player->yvel = 0.66;
			player->xvel -= 1.0;
			break;
		case WALL_JUMP_LEFT:
			player->yacc = -0.8;
			player->yvel = 0.66;
			player->xvel += 1.0;
			break;
		case FLAP:
			//player->yvel = 0.5;
			break;
		case FAST_FALL_AND_PAINT:
			player->yacc = -3.0;
			break;
	}
}
