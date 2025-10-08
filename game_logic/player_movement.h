#ifndef PLAYER_MOVEMENT_H
#define PLAYER_MOVEMENT_H

#include "physics.h"
#include "input.h"
#include "time.h"

typedef enum HorizontalMovement {
	HORIZONTAL_NONE,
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
	VERTICAL_NONE,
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
} Movement;

Movement read_current_movement(Time time, PhysicsObject player, PlayerInput input, PlayerInputTimers timers);
void apply_movement(Time time, PhysicsObject* player, Movement movement);

#endif 
