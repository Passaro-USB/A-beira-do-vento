#include "window.h"

static int width;
static int height;
static bool just_resized;

void _on_window_resize(GLFWwindow* window, int n_width, int n_height) {
	just_resized = true;
	width = n_width;
	height = n_height;
}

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
	glfwSwapInterval(1);
	glfwSetFramebufferSizeCallback(window->window, _on_window_resize);
	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);  
}

void window_update_viewport_size(Window* window, TextureRenderUniforms uniforms) {
	if (just_resized) {
		glViewport(0, 0, width, height);
		window->width = width;
		window->height = height;
		glUseProgram(window->render.shader_program);
		glUniform1f(uniforms.height_to_width_ratio, height / (float)width);
		glUniform2f(uniforms.camera_pos, 0.0, 0.0);
		just_resized = false;
	}
}

void window_close(Window* window) {
	glDeleteProgram(window->render.shader_program);
	glfwTerminate();
}
