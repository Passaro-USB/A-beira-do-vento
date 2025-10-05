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
	float xtime;
	float ytime;
	float xoverlap;
	float yoverlap;
	float xcollision;
	float ycollision;
} Collision;

typedef struct PhysicsObject {
	float xpos;
	float ypos;
	float xvel;
	float yvel;
	float xacc;
	float yacc;
} PhysicsObject;

void update_object_physics(PhysicsObject* object, Time time);
Collision check_object_collision(Time time, PhysicsObject* a, Collider a_col,
		PhysicsObject* b, Collider b_col);
void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision);

#endif
