#include "physics.h"

void update_object_physics(PhysicsObject* object, Time time) {
	object->xvel += object->xacc * time.delta;
	object->yvel += object->yacc * time.delta;
	object->xpos += object->xvel * time.delta;
	object->ypos += object->yvel * time.delta;
}

Collision check_object_collision(Time time, PhysicsObject* a, Collider a_col,
		PhysicsObject* b, Collider b_col) {
	Collision collision = {0};
	float raw_x_distance = b->xpos - a->xpos;
	float raw_y_distance = b->ypos - a->ypos;
	float x_distance = fabs(raw_x_distance) - (a_col.xsize + b_col.xsize);
	float y_distance = fabs(raw_y_distance) - (a_col.ysize + b_col.ysize);
	collision.xoverlap = -x_distance;
	collision.yoverlap = -y_distance;
	// Because this position does not account for the velocity, the collision will not be detected if
	// the object is fast enough so it surpasses the collision pos. This makes using the time based collision
	// useless, like you, so fix it.
	collision.xcollision = (a->xpos + b->xpos) / 2.0;
	collision.ycollision = (a->ypos + b->ypos) / 2.0;
	float x_approach = (a->xvel - b->xvel) * (a->xpos <= b->xpos? 1:-1);
	float y_approach = (a->yvel - b->yvel) * (a->ypos <= b->ypos? 1:-1);
	float x_time = x_approach != 0.0? x_distance / x_approach : 10000000;
	float y_time = y_approach != 0.0? y_distance / y_approach : 10000000;
	collision.xtime = x_time;
	collision.ytime = y_time;
	collision.colliding = (x_time <= time.delta && x_approach >= 0.0 && y_distance <= 0.0) ||
		(y_time <= time.delta && y_approach >= 0.0 && y_distance <= 0.0);
	return collision;
}

void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision) {

	// All these 0.1 constants are guesses, they are just a margin to
	// ensure the new position is out of the object
	if (collision.xtime < collision.ytime) {
		if (o->xpos >= collision.xcollision) {
			o->xpos += fmaxf(collision.xoverlap, 0.0) / 2.0 + 0.1 * time.delta;
		} else {
			o->xpos -= fmaxf(collision.xoverlap, 0.0) / 2.0 + 0.1 * time.delta;
		}
	} else {
		if (o->ypos >= collision.ycollision) {
			o->ypos += collision.yoverlap / 2.0 + 0.1 * time.delta;
		} else {
			o->ypos -= collision.yoverlap / 2.0 + 0.1 * time.delta;
		}
	}
}
