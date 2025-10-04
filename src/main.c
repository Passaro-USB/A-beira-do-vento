#define STB_IMAGE_IMPLEMENTATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include "window.h"
#include "render.h"
#include "asset_loader.h"
#include "texture_builder.h"
#include "shape.h"
#include "time.h"
#include "input.h"

int main(void) {
	Window window = {};
	window_init(&window);
	window.render.shader_program = create_std_program(
			"vertex.glsl", "frag.glsl");

	RenderableTexture atlas = {};
	TextureRenderUniforms uniforms = {};
	build_texture_from_file(&window, &atlas, &uniforms,
			"atlas.png");
	glUseProgram(window.render.shader_program);
	glUniform1f(uniforms.height_to_width_ratio, 600.0 / 800.0);
	glUniform2f(uniforms.camera_pos, 0.0, 0.0);

	GLuint ids[1] = {0};
	Transform transforms[1] = {{
		.xpos = 0.0,
		.ypos = 0.0,
		.xscale = 0.25,
		.yscale = 0.25,
	}};

	make_square_shape_array(&atlas.index_count,
			&atlas.vao, &atlas.vbo, &atlas.ebo);

	Time time = {0};
	PlayerInput input = {};
	PlayerInputTimers input_timers = create_input_timers(&time);

	time.global_timer = glfwGetTime();
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	while (!glfwWindowShouldClose(window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		render_update_texture_instances(&window.render,
				atlas, uniforms,
				ids, transforms, 1);
		update_input(window.window, &input);
		update_input_timers(window.window, input, &time, &input_timers);
		update_timers(&time);
		render_update(window.render);
		glfwSwapBuffers(window.window);
		glfwPollEvents();
	}
	delete_texture(&atlas);
	window_close(&window);
	return 0;
}
