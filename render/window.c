#include "window.h"

void window_init(Window* window) {
	if (!glfwInit()) {
		printf("Glfw intialization error\n");
		return -1;
	}
	window->window = glfwCreateWindow(800, 600, "Helloa World", 0, 0);
	if (!window->window) {
		glfwTerminate();
		printf("Window Initialization Error\n");
		return -1;
	}
	glfwMakeContextCurrent(window->window);
	if (glewInit() != GLEW_OK) {
		glfwTerminate();
		printf("Glew Initilization Error\n");
		return -1;
	}
}

void window_close(Window* window) {
	glDeleteProgram(window->render.shader_program);
	glfwTerminate();
}
