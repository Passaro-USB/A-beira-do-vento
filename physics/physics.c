#include "physics.h"

void update_object_physics(PhysicsObject* object, Time time) {
	object->xvel += object->xacc * time.delta;
	object->yvel += object->yacc * time.delta;
	object->xpos += object->xvel * time.delta;
	object->ypos += object->yvel * time.delta;
}

Collision check_object_collision(Time time, PhysicsObject* objects, Collider* colliders,
		uint32_t a_id, uint32_t b_id) {
	Collision collision = {0};
	float raw_x_distance = objects[b_id].xpos - objects[a_id].xpos;
	float raw_y_distance = objects[b_id].ypos - objects[a_id].ypos;
	float x_distance = fabsf(raw_x_distance) - (colliders[a_id].xsize + colliders[b_id].xsize);
	float y_distance = fabsf(raw_y_distance) - (colliders[a_id].ysize + colliders[b_id].ysize);
	bool x_collision = x_distance < 0.0;
	bool y_collision = y_distance < 0.0;
	collision.comparison_point_x = (objects[b_id].xpos + objects[a_id].xpos) / 2.0;
	collision.comparison_point_y = (objects[b_id].ypos + objects[a_id].ypos) / 2.0;
	collision.x_distance = x_distance;
	collision.y_distance = y_distance;
	collision.colliding = x_collision && y_collision;
	collision.a_id = a_id;
	collision.b_id = b_id;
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
		//o->yvel *= -o->bounce;
	}
}
