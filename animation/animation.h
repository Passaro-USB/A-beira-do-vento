#ifndef ANIMATION_H
#define ANIMATION_H

#include <stdint.h>
#include <stdlib.h>
#include "objects.h"
#include "time.h"

typedef struct Animation {
	uint32_t* sprites;
	float* durations;
	size_t count;
	uint32_t id;
} Animation;

void update_animation(GameObjects* objects, uint32_t id, Animation type, Time time, float speed);

#endif 
