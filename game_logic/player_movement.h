#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "physics.h"
#include "input.h"
#include "time.h"

typedef enum HorizontalMovement {
	HORIZONTAL_NONE,
	HORIZONTAL_ON_WALL_LEFT,
	HORIZONTAL_ON_WALL_RIGHT,
	HORIZONTAL_HOLD_WALL_LEFT,
	HORIZONTAL_HOLD_WALL_RIGHT,
	HORIZONTAL_AIR_NONE,
	AIR_CONTROL_RIGHT,
	AIR_CONTROL_LEFT,
	WALK_RIGHT,
	WALK_LEFT,
	RUN_RIGHT,
	RUN_LEFT,
	SLIDE_AND_PAINT
} HorizontalMovement;

typedef enum VerticalMovement {
	VERTICAL_ON_GROUND,
	VERTICAL_FALL,
	RISE,
	HEAVY_RISE,
	JUMP_AND_PAINT,
	JUMP,
	WALL_JUMP_RIGHT,
	WALL_JUMP_LEFT,
	FLAP,
	FAST_FALL_AND_PAINT,
} VerticalMovement;

typedef struct Movement {
	HorizontalMovement horizontal;
	VerticalMovement vertical;
	bool painting;
	uint32_t cayote_timer;
	uint32_t last_jump_input;
	uint32_t jump_cooldown;
	uint32_t wall_jump_cooldown;
	uint32_t flap_cooldown;
	uint32_t wall_hold_timer;
	bool can_flap;
} Movement;

void init_movement_timers(Time* time, Movement* movement);
void read_current_movement(Movement* movement, Time* time, PhysicsObject player,
		PlayerInput input, PlayerInputTimers timers);
void apply_movement(Time time, PhysicsObject* player, Movement movement);

#endif 
