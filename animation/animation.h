#ifndef ANIMATION_H
#define ANIMATION_H

typedef struct Animation {
	uint32_t* sprites;
	float* durations;
	size_t count;
	uint32_t id;
} Animation;

#endif 
