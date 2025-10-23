#include "player_movement.h"

#define JMPSPD 1.35

void init_movement_timers(Time* time, Movement* movement) {
	movement->cayote_timer = create_timer(time, COUNT_DOWN, 0.15);
	movement->last_jump_input = create_timer(time, COUNT_UP, 10.0);
	movement->jump_cooldown = create_timer(time, COUNT_DOWN, 0.5);
	movement->wall_jump_cooldown = create_timer(time, COUNT_DOWN, 0.3);
	movement->wall_hold_timer = create_timer(time, COUNT_UP, 0.6);
}

void read_current_movement(Movement* movement, Time* time, PhysicsObject player,
		PlayerInput input, PlayerInputTimers timers) {
	movement->horizontal = HORIZONTAL_NONE;
	movement->vertical = VERTICAL_FALL;
	movement->painting = false;

	if (player.downward_collision) {
		reset_timer(time, movement->wall_hold_timer);
		movement->can_flap = true;
		set_timer_max(time, movement->wall_jump_cooldown);
		reset_timer(time, movement->cayote_timer);
		movement->vertical = VERTICAL_ON_GROUND;
		if (!input.key_a && input.key_d && read_timer(time, timers.key_d_last_released) < 0.5) {
			movement->horizontal = WALK_RIGHT;
		} else if (!input.key_a && input.key_d && read_timer(time, timers.key_d_last_released) > 0.5) {
			movement->horizontal = RUN_RIGHT;
		} 

		if (!input.key_d && input.key_a && read_timer(time, timers.key_a_last_released) < 0.5) {
			movement->horizontal = WALK_LEFT;
		} else if (!input.key_d && input.key_a && read_timer(time, timers.key_a_last_released) > 0.5) {
			movement->horizontal = RUN_LEFT;
		} 

		if (fabs(player.xvel) > 0.2 && input.key_s) {
			movement->horizontal = SLIDE_AND_PAINT;
			movement->painting = true;
		}

		if ((input.key_space || read_timer(time, timers.key_space_last_pressed) < 0.1)
				&& read_timer(time, timers.key_space_last_released) < 0.05) {
			reset_timer(time, movement->jump_cooldown);
			if (input.key_s) {
				movement->vertical = JUMP_AND_PAINT;
			} else {
				movement->vertical = JUMP;
			}
		}
	} else if (player.left_collision) {
		movement->can_flap = true;
		if (read_timer(time, movement->wall_hold_timer) < 0.2) {
			movement->horizontal = HORIZONTAL_HOLD_WALL_LEFT;
		} else {
			movement->horizontal = HORIZONTAL_ON_WALL_LEFT;
		}
		if ((input.key_space)
				&& read_timer(time, movement->wall_jump_cooldown) == 0.0) {
			reset_timer(time, movement->wall_jump_cooldown);
			movement->vertical = WALL_JUMP_RIGHT;
			movement->horizontal = HORIZONTAL_AIR_NONE;
		}
	} else if (player.right_collision) {
		movement->can_flap = true;
		if (read_timer(time, movement->wall_hold_timer) < 0.2) {
			movement->horizontal = HORIZONTAL_HOLD_WALL_RIGHT;
		} else {
			movement->horizontal = HORIZONTAL_ON_WALL_RIGHT;
		}
		if ((input.key_space)
				&& read_timer(time, movement->wall_jump_cooldown) == 0.0) {
			reset_timer(time, movement->wall_jump_cooldown);
			movement->vertical = WALL_JUMP_LEFT;
			movement->horizontal = HORIZONTAL_AIR_NONE;
		}
	} else {
		reset_timer(time, movement->wall_hold_timer);
		//reset_timer(time, timers.key_a_last_released);
		//reset_timer(time, timers.key_d_last_released);
		if (input.key_space) {
			if (read_timer(time, movement->cayote_timer) > 0.0 
				&& (input.key_space || read_timer(time, timers.key_space_last_pressed) < 0.1)
				&& read_timer(time, timers.key_space_last_released) < 0.05) {
				if (input.key_s) {
					movement->vertical = JUMP_AND_PAINT;
					movement->painting = true;
				} else {
					movement->vertical = JUMP;
				}
				//player.yvel < 0.05 
			} else if (read_timer(time, timers.key_space_last_released) < 0.05
					&& read_timer(time, movement->wall_jump_cooldown) == 0.0 && movement->can_flap) {
				movement->can_flap = false;
				movement->vertical = FLAP;
			} else {
				movement->vertical = RISE;
			}
		} else if (input.key_s) {
			movement->vertical = FAST_FALL_AND_PAINT;
			movement->painting = true;
		}

		if (!input.key_a && input.key_d) {
			movement->horizontal = AIR_CONTROL_RIGHT;
		} else if (!input.key_d && input.key_a) {
			movement->horizontal = AIR_CONTROL_LEFT;
		}  else {
			movement->horizontal = HORIZONTAL_AIR_NONE;
		}
	}
}

void apply_movement(Time time, PhysicsObject* player, Movement movement) {
	switch (movement.horizontal) {
		case HORIZONTAL_NONE:
			player->xacc = -7.2 * (player->xvel > 0.0? 1 : -1);
			if (fabs(player->xvel) < 0.05) {
				player->xvel = 0;
			}
			break;
		case HORIZONTAL_ON_WALL_LEFT:
			player->xvel = 0.0;
			player->yvel += -4.5 * time.delta * (player->yvel > 0.0? 1 : -1);
			player->yacc = -3.333333 * (JMPSPD * JMPSPD);
			break;
		case HORIZONTAL_ON_WALL_RIGHT:
			player->xvel = 0.0;
			player->yvel += -4.5 * time.delta * (player->yvel > 0.0? 1 : -1);
			player->yacc = -3.333333 * (JMPSPD * JMPSPD);
			break;
		case HORIZONTAL_HOLD_WALL_LEFT:
			player->xvel = 0.0;
			player->yvel = -0.1;
			break;
		case HORIZONTAL_HOLD_WALL_RIGHT:
			player->xvel = 0.0;
			player->yvel = -0.1;
			break;
		case HORIZONTAL_AIR_NONE:
			player->xacc = -1.2 * (player->xvel > 0.0? 1 : -1);
			player->xvel = fmax(fmin(player->xvel, 1.5), -1.5);
			if (fabs(player->xvel) < 0.05) {
				player->xvel = 0;
			}
			break;
		case AIR_CONTROL_RIGHT:
			player->xacc = 2.0;
			player->xvel = fmin(player->xvel, 1.5);
			break;
		case AIR_CONTROL_LEFT:
			player->xacc = -2.0;
			player->xvel = fmax(player->xvel, -1.5);
			break;
		case WALK_RIGHT:
			player->xacc = 5.4;
			player->xvel = fmin(player->xvel, 1.0);
			break;
		case WALK_LEFT:
			player->xacc = -5.4;
			player->xvel = fmax(player->xvel, -1.0);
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
			player->xvel *= 1 + 1.5 * time.delta;
			player->xvel = fmin(fmax(player->xvel, -2.0), 2.0);
			player->xacc = 0.0;
			break;
	}

	switch (movement.vertical) {
		case VERTICAL_ON_GROUND:
		case VERTICAL_FALL:
			player->yacc = -2.5 * (JMPSPD * JMPSPD);
			break;
		case RISE:
			player->yacc = -1.0 * (JMPSPD * JMPSPD);
			break;
		case JUMP_AND_PAINT:
			player->yvel = 0.7 * JMPSPD;
			break;
		case JUMP:
			player->yvel = 0.9 * JMPSPD;
			break;
		case WALL_JUMP_RIGHT:
			player->yvel = 0.7 * JMPSPD;
			player->xvel = -0.7;
			break;
		case WALL_JUMP_LEFT:
			player->yvel = 0.7 * JMPSPD;
			player->xvel = 0.7;
			break;
		case FLAP:
			player->yvel = 0.7 * JMPSPD;
			break;
		case FAST_FALL_AND_PAINT:
			player->yacc = -3.3333333 * (JMPSPD * JMPSPD);
			break;
	}
}

