#include "input.h"

void update_input(GLFWwindow* window, PlayerInput* input) {
	input->key_a = glfwGetKey(window, GLFW_KEY_A);
	input->key_d = glfwGetKey(window, GLFW_KEY_D);
	input->key_w = glfwGetKey(window, GLFW_KEY_W);
	input->key_s = glfwGetKey(window, GLFW_KEY_S);
	input->key_space = glfwGetKey(window, GLFW_KEY_SPACE);
}

PlayerInputTimers create_input_timers(Time* time) {
	return (PlayerInputTimers) {
		.key_a_last_pressed = create_timer(time, COUNT_UP, 10.0),
		.key_d_last_pressed = create_timer(time, COUNT_UP, 10.0),
		.key_w_last_pressed = create_timer(time, COUNT_UP, 10.0),
		.key_s_last_pressed = create_timer(time, COUNT_UP, 10.0),
		.key_space_last_pressed = create_timer(time, COUNT_UP, 10.0),
		.key_a_last_released = create_timer(time, COUNT_UP, 10.0),
		.key_d_last_released = create_timer(time, COUNT_UP, 10.0),
		.key_w_last_released = create_timer(time, COUNT_UP, 10.0),
		.key_s_last_released = create_timer(time, COUNT_UP, 10.0),
		.key_space_last_released = create_timer(time, COUNT_UP, 10.0),
	};
}

void update_input_timers(GLFWwindow* window, PlayerInput* input, Time* time, PlayerInputTimers* timers) {
	if (input->key_a == GLFW_PRESS) {
		reset_timer(time, timers->key_a_last_pressed);
	} else {
		reset_timer(time, timers->key_a_last_released);
	}
	if (input->key_d == GLFW_PRESS) {
		reset_timer(time, timers->key_d_last_pressed);
	} else {
		reset_timer(time, timers->key_d_last_released);
	}
	if (input->key_w == GLFW_PRESS) {
		reset_timer(time, timers->key_w_last_pressed);
	} else {
		reset_timer(time, timers->key_w_last_released);
	}
	if (input->key_s == GLFW_PRESS) {
		reset_timer(time, timers->key_s_last_pressed);
	} else {
		reset_timer(time, timers->key_s_last_released);
	}
	if (input->key_space == GLFW_PRESS) {
		reset_timer(time, timers->key_space_last_pressed);
	} else {
		reset_timer(time, timers->key_space_last_released);
	}
}
