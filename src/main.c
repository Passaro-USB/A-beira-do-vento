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
#include "player_movement.h"

int main(void) {
	Window window = {};
	window_init(&window);
	window.render.shader_program = create_std_program(
			"vertex.glsl", "frag.glsl");

	FILE* objects_file = fopen("objects", "r");
	if (objects_file == NULL) {
		printf("Could not find objects file\n");
	}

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
	Movement player_movement = {0};
	init_movement_timers(&time, &player_movement);
	GameObjects objects = {0};
	Collision col;
	
	load_objects(objects_file, &objects, 0);

	//objects.physic_objects[0].bounce = 1.0;
	//objects.physic_objects[0].yvel = -0.5;

	load_objects(objects_file, &objects, 2);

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
				objects.physic_objects[i].upward_collision = false;
				objects.physic_objects[i].downward_collision = false;
				objects.physic_objects[i].left_collision = false;
				objects.physic_objects[i].right_collision = false;
				update_object_physics(&objects.physic_objects[i], time);
				for (size_t j = 0; j < objects.count; j ++) {
					if (i == j) {continue;}
					col = check_object_collision(time, &objects.physic_objects[i], objects.object_colliders[i],
							&objects.physic_objects[j], objects.object_colliders[j]);
					if (col.colliding) {
						fix_object_collision(time, &objects.physic_objects[i], objects.object_colliders[i], col);
					}
				}
				objects.transforms[i].xpos = objects.physic_objects[i].xpos;
				objects.transforms[i].ypos = objects.physic_objects[i].ypos;
			}
		}
		read_current_movement(&player_movement, &time, objects.physic_objects[0], input, input_timers);
		//printf("horizontal: %i\n", player_movement.horizontal);
		if (player_movement.vertical > 1) {
			//printf("vertical: %i\n", player_movement.vertical);
		}
		//printf("upward: %i\n", objects.physic_objects[0].upward_collision);
		//printf("downward: %i\n", objects.physic_objects[0].downward_collision);
		//printf("left: %i\n", objects.physic_objects[0].left_collision);
		//printf("right: %i\n", objects.physic_objects[0].right_collision);
		//printf("horizontal: %i\n", player_movement.horizontal);
		//printf("vertical: %f\n", objects.physic_objects[0].yacc);
		apply_movement(time, &objects.physic_objects[0], player_movement);
		update_timers(&time);
		render_update(window.render);
		glfwSwapBuffers(window.window);
		glfwPollEvents();
	}
	delete_texture(&atlas);
	window_close(&window);
	fclose(objects_file);
	return 0;
}
