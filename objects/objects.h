#ifndef SCREEN_LOADER_H
#define SCREEN_LOADER_H

#include "render.h"
#include "physics.h"

#define OBJECT_GROUP_SIZE 256

typedef struct GameObjects {
	PhysicsObject physic_objects[OBJECT_GROUP_SIZE];
	Collider object_colliders[OBJECT_GROUP_SIZE];
	Transform transforms[OBJECT_GROUP_SIZE];
	uint32_t sprite_ids[OBJECT_GROUP_SIZE];
	bool active[OBJECT_GROUP_SIZE];
	size_t count;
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
