#ifndef WINDOW_ROUTINES
#define WINDOW_ROUTINES

#include "render.h"

typedef struct Window {
	GLFWwindow* window;
	uint32_t width;
	uint32_t height;
	Render render;
} Window;

void window_init(Window* window);
void window_close(Window* window);

#endif 
