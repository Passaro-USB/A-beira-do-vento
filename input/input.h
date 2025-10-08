#ifndef INPUT_H
#define INPUT_H

#include <GLFW/glfw3.h>
#include "time.h"
#include "math.h"

typedef struct PlayerInput {
	bool key_a;
	bool key_d;
	bool key_w;
	bool key_s;
	bool key_space;
} PlayerInput;

typedef struct PlayerInputTimers {
	uint32_t key_a_last_pressed;
	uint32_t key_d_last_pressed;
	uint32_t key_w_last_pressed;
	uint32_t key_s_last_pressed;
	uint32_t key_space_last_pressed;
	uint32_t key_a_last_released;
	uint32_t key_d_last_released;
	uint32_t key_w_last_released;
	uint32_t key_s_last_released;
	uint32_t key_space_last_released;
} PlayerInputTimers;

void update_input(GLFWwindow* window, PlayerInput* input);
PlayerInputTimers create_input_timers();
void update_input_timers(GLFWwindow* window, PlayerInput* input, Time* time, PlayerInputTimers* timers);

#endif
