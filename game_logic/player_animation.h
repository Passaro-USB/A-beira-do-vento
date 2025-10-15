#ifndef PLAYER_ANIMATION_H
#define PLAYER_ANIMATION_H

#include <stdint.h>
#include "objects.h"
#include "time.h"
#include "player_movement.h"

typedef struct PlayerAnimation {
	uint32_t triggered_animation;
	uint32_t current_animation;
	float speed;
} PlayerAnimation;

void update_player_animation(PlayerAnimation* animation, Time* time, 
		GameObjects* objects, uint32_t id, Movement player_movement);

#endif
