#ifndef OBJECTS_H
#define OBJECTS_H

#include "render.h"
#include "physics.h"

#define OBJECT_GROUP_SIZE 32
#define INTERFACE_OBJECT_GROUP_SIZE 16

typedef struct InterfaceObjects {
	uint32_t object_types[INTERFACE_OBJECT_GROUP_SIZE];
	uint32_t object_groups[INTERFACE_OBJECT_GROUP_SIZE];
	Transform transforms[INTERFACE_OBJECT_GROUP_SIZE];
	uint32_t sprite_ids[INTERFACE_OBJECT_GROUP_SIZE];
	float paralax_constant[INTERFACE_OBJECT_GROUP_SIZE];
	size_t count;
	size_t space;
	uint32_t first_locked;
} InterfaceObjects;

typedef struct GameObjects {
	PhysicsObject physic_objects[OBJECT_GROUP_SIZE];
	Collider object_colliders[OBJECT_GROUP_SIZE];
	Transform transforms[OBJECT_GROUP_SIZE];
	uint32_t animation_index[OBJECT_GROUP_SIZE];
	uint32_t sprite_ids[OBJECT_GROUP_SIZE];
	uint32_t object_types[OBJECT_GROUP_SIZE];
	uint32_t object_groups[OBJECT_GROUP_SIZE];
	bool active[OBJECT_GROUP_SIZE];
	float paralax_constant[OBJECT_GROUP_SIZE];
	float animation_timers[OBJECT_GROUP_SIZE];
	size_t count;
	size_t space;
	uint32_t first_locked;
} GameObjects;

typedef struct Screen {
	uint32_t start_id;
	uint32_t count;
	uint32_t xpos;
	uint32_t ypos;
	uint32_t xsize;
	uint32_t ysize;
} Screen;

typedef struct GameArea {
	Screen last;
	Screen current;
	Screen next;
} GameArea;

#endif
