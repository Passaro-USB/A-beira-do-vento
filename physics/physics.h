#ifndef PHYSICS_H
#define PHYSICS_H

#include <math.h>
#include <stdbool.h>
#include "time.h"

typedef struct Collider {
	float xsize;
	float ysize;
} Collider;

typedef struct Collision {
	bool colliding;
	float x_distance;
	float y_distance;
	float comparison_point_x;
	float comparison_point_y;
} Collision;

typedef struct PhysicsObject {
	bool fixed;
	float xpos;
	float ypos;
	float xvel;
	float yvel;
	float xacc;
	float yacc;
	float bounce;
	bool upward_collision;
	bool downward_collision;
	bool left_collision;
	bool right_collision;
} PhysicsObject;

void update_object_physics(PhysicsObject* object, Time time);
Collision check_object_collision(Time time, PhysicsObject* a, Collider a_col,
		PhysicsObject* b, Collider b_col);
void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision);

#endif
