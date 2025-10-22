#ifndef PHYSICS_H
#define PHYSICS_H

#include <math.h>
#include <stdbool.h>
#include "time.h"

typedef struct Collider {
	float xsize;
	float ysize;
	float xoffset;
	float yoffset;
} Collider;

typedef struct Collision {
	bool colliding;
	float x_distance;
	float y_distance;
	float comparison_point_x;
	float comparison_point_y;
	uint32_t a_id;
	uint32_t b_id;
	bool either_not_collidable;
} Collision;

typedef struct PhysicsObject {
	bool fixed;
	bool collidable;
	bool facing_left;
	float xpos;
	float ypos;
	float xvel;
	float yvel;
	float x_indirect_vel;
	float y_indirect_vel;
	float xacc;
	float yacc;
	float bounce;
	bool upward_collision;
	bool downward_collision;
	bool left_collision;
	bool right_collision;
} PhysicsObject;

void update_object_physics(PhysicsObject* object, Time time);
Collision check_object_collision(Time time, PhysicsObject* objects, Collider* colliders,
		uint32_t a, uint32_t b);
void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision);

#endif
