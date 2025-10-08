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
	float x_distance = fabsf(raw_x_distance) - (a_col.xsize + b_col.xsize);
	float y_distance = fabsf(raw_y_distance) - (a_col.ysize + b_col.ysize);
	bool x_collision = x_distance < 0.0;
	bool y_collision = y_distance < 0.0;
	collision.comparison_point_x = (b->xpos + a->xpos) / 2.0;
	collision.comparison_point_y = (b->ypos + a->ypos) / 2.0;
	collision.x_distance = x_distance;
	collision.y_distance = y_distance;
	collision.colliding = x_collision && y_collision;
	return collision;
}

void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision) {
	if (o->fixed) {return;}
	if (collision.x_distance > collision.y_distance) {
		if (o->xpos < collision.comparison_point_x) {
			o->xpos += collision.x_distance;
			o->left_collision = true;
			if (o->xvel < 0.0) {
				o->xvel *= -o->bounce;
			}
		} else {
			o->xpos -= collision.x_distance;
			o->right_collision = true;
			if (o->xvel > 0.0) {
				o->xvel *= -o->bounce;
			}
		}
	} else {
		if (o->ypos < collision.comparison_point_y) {
			o->ypos += collision.y_distance;
			o->upward_collision = true;
			if (o->yvel > 0.0) {
				o->yvel *= -o->bounce;
			}
		} else {
			o->ypos -= collision.y_distance;
			o->downward_collision = true;
			if (o->yvel < 0.0) {
				o->yvel *= -o->bounce;
			}
		}
		o->yvel *= -o->bounce;
	}
}
