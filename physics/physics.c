#include "physics.h"

void update_object_physics(PhysicsObject* object, Time time) {
	object->xvel += object->xacc * time.delta;
	object->yvel += object->yacc * time.delta;
	object->xpos += (object->xvel + object->x_indirect_vel) * time.delta;
	object->ypos += (object->yvel + object->y_indirect_vel) * time.delta;
}

Collision check_object_collision(Time time, PhysicsObject* objects, Collider* colliders,
		uint32_t a_id, uint32_t b_id) {
	Collision collision = {0};
	float a_dir = objects[a_id].facing_left? 1 : -1;
	float b_dir = objects[b_id].facing_left? 1 : -1;
	float offseted_a_x_pos = objects[a_id].xpos - colliders[a_id].xoffset * a_dir;
	float offseted_b_x_pos = objects[b_id].xpos - colliders[b_id].xoffset * b_dir;
	float raw_x_distance = offseted_b_x_pos - offseted_a_x_pos;
	float offseted_a_y_pos = objects[a_id].ypos - colliders[a_id].yoffset * a_dir;
	float offseted_b_y_pos = objects[b_id].ypos - colliders[b_id].yoffset * b_dir;
	float raw_y_distance = offseted_b_y_pos - offseted_a_y_pos;
	float x_distance = fabsf(raw_x_distance) - (colliders[a_id].xsize + colliders[b_id].xsize);
	float y_distance = fabsf(raw_y_distance) - (colliders[a_id].ysize + colliders[b_id].ysize);
	bool x_collision = x_distance < 0.0;
	bool y_collision = y_distance < 0.0;
	collision.comparison_point_x = (offseted_b_x_pos + offseted_a_x_pos) / 2.0;
	collision.comparison_point_y = (offseted_b_y_pos + offseted_a_y_pos) / 2.0;
	collision.x_distance = x_distance;
	collision.y_distance = y_distance;
	collision.colliding = x_collision && y_collision;
	collision.a_id = a_id;
	collision.b_id = b_id;
	collision.either_not_collidable = !objects[a_id].collidable
		|| !objects[b_id].collidable;
	return collision;
}

void fix_object_collision(Time time, PhysicsObject* o, Collider col, Collision collision) {
	if (o->fixed || collision.either_not_collidable) {return;}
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
