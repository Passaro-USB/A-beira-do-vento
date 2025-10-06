#define STB_IMAGE_IMPLEMENTATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include "window.h"
#include "render.h"
#include "shape.h"
#include "texture_builder.h"
#include "screen_loader.h"
#include "time.h"
#include "input.h"
#include "physics.h"
#include "objects.h"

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

	make_square_shape_array(&atlas.index_count,
			&atlas.vao, &atlas.vbo, &atlas.ebo);

	Time time = {0};
	PlayerInput input = {};
	PlayerInputTimers input_timers = create_input_timers(&time);
	GameObjects objects = {0};
	Collision col;
	
	objects.physic_objects[0].bounce = 1.0;
	objects.physic_objects[0].yvel = -10.0;
	objects.object_colliders[0].xsize = 0.3;
	objects.object_colliders[0].ysize = 0.3;
	objects.transforms[0].xscale = 0.3;
	objects.transforms[0].yscale = 0.3;
	objects.object_colliders[1].xsize = 1.0;
	objects.object_colliders[1].ysize = 0.1;
	objects.transforms[1].xscale = 1.0;
	objects.transforms[1].yscale = 0.1;
	objects.physic_objects[1].ypos = 0.9;
	objects.count = 2;

	load_objects(&objects, 2, "objects");

	time.global_timer = glfwGetTime();
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	while (!glfwWindowShouldClose(window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		window_update_viewport_size(&window, uniforms);
		render_update_texture_instances(&window.render,
				atlas, uniforms,
				objects.sprite_ids, objects.transforms, objects.count);
		update_input(window.window, &input);
		update_input_timers(window.window, &input, &time, &input_timers);
		if (time.delta < 1.0 / 30.0) {
			for (size_t i = 0; i < objects.count; i ++) {
				for (size_t j = 0; j < objects.count; j ++) {
					if (i == j) {continue;}
					col = check_object_collision(time, &objects.physic_objects[i], objects.object_colliders[i],
							&objects.physic_objects[j], objects.object_colliders[j]);
					if (col.colliding) {
						fix_object_collision(time, &objects.physic_objects[0], objects.object_colliders[0], col);
					}
				}
				update_object_physics(&objects.physic_objects[i], time);
				objects.transforms[i].xpos = objects.physic_objects[i].xpos;
				objects.transforms[i].ypos = objects.physic_objects[i].ypos;
			}
		}
		if (read_timer(&time, input_timers.key_space_last_pressed) == 0.0) {
			objects.physic_objects[0].yvel *= -1;
			objects.physic_objects[0].yacc *= -1;
		}
		update_timers(&time);
		render_update(window.render);
		glfwSwapBuffers(window.window);
		glfwPollEvents();
	}
	delete_texture(&atlas);
	window_close(&window);
	return 0;
}
