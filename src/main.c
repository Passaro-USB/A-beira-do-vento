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

#define SCREEN_SPACE_BEGIN 1
#define MAX_SCREENS 4
#define MAX_OBJECTS_PER_SCREEN 5
#define SCREEN_SIZE (40 * GRID_SIZE)

int main(void) {
	Window window = {};
	window_init(&window);
	window.render.shader_program = create_std_program(
			"vertex.glsl", "frag.glsl");

	FILE* objects_file = fopen("objects", "r");
	if (objects_file == NULL) {
		printf("Could not find objects file\n");
	}

	FILE* templates_file = fopen("templates", "r");
	if (templates_file == NULL) {
		printf("Could not find templates file\n");
	}

	FILE* animations_file = fopen("animations", "r");
	if (animations_file == NULL) {
		printf("Could not find animations file\n");
	}

	FILE* sounds_file = fopen("sounds", "r");
	if (sounds_file == NULL) {
		printf("Could not find sounds file\n");
	}

	RenderableTexture atlas = {.tiles_per_row = 4, .tile_width = 0.25, .tile_height = 0.20};
	TextureRenderUniforms uniforms = {};
	build_texture_from_file(&window, &atlas, &uniforms,
			"atlas.png");
	glUseProgram(window.render.shader_program);
	glUniform1f(uniforms.height_to_width_ratio, 600.0 / 800.0);
	glUniform2f(uniforms.camera_pos, 0.0, 0.0);
	glUniform2f(uniforms.tile_size, atlas.tile_width, atlas.tile_height);

	make_square_shape_array(&atlas.index_count,
			&atlas.vao, &atlas.vbo, &atlas.ebo);

	Time time = {0};
	PlayerInput input = {};
	PlayerInputTimers input_timers = create_input_timers(&time);
	Movement player_movement = {0};
	init_movement_timers(&time, &player_movement);
	GameObjects templates = {0};
	GameObjects objects = {0};
	Collision col;
	float camera_offset_x = 0.0;
	float camera_offset_y = -0.1;
	float camera_x = 0;
	float camera_y = 0;
	float camera_f = 4.0;
	float camera_tolerance_x = 0.5;
	float camera_tolerance_y = 0.4;
	float camera_max_distance = 0.7;
	bool tracking = false;

	Animation animations[8];
	load_animations(animations_file, &animations);
	
	Sound sounds[2];
	load_sounds(sounds_file, &sounds);
	load_templates(templates_file, &templates);
	load_objects(objects_file, &templates, &objects, 0);
	objects.transforms[0].xscale *= 32.0 / 22.0;
	objects.transforms[0].yscale *= 32.0 / 22.0;
	uint32_t current_screen = 0;

	uint32_t current_animation = 0;
	uint32_t triggered_animation = 0;
	bool animation_played = false;

	time.global_timer = glfwGetTime();
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	while (!glfwWindowShouldClose(window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		window_update_viewport_size(&window, uniforms);
		render_update_texture_instances(&window.render,
				atlas, uniforms,
				objects.sprite_ids, objects.transforms, objects.space);
		float camera_x_diff = objects.physic_objects[0].xpos - camera_x;
		float camera_y_diff = objects.physic_objects[0].ypos - camera_y;
		if (current_screen <= 1 || (objects.physic_objects[0].xpos - SCREEN_SIZE * 0.50 > (current_screen - 1) * SCREEN_SIZE && current_screen < 9)) {
			current_screen++;
			load_objects(objects_file, &templates, &objects, SCREEN_SPACE_BEGIN +
					(current_screen % MAX_SCREENS) * MAX_OBJECTS_PER_SCREEN);
		}
		if (fabs(camera_x_diff) < 0.05) {
			tracking = false;
		}
		if (tracking || fabs(camera_x_diff) > camera_tolerance_x) {
			tracking = true;
			camera_x = camera_x * (1 - camera_f * time.delta) 
				+ (objects.physic_objects[0].xpos) * camera_f * time.delta;
		}
		if (fabs(camera_x_diff) > camera_max_distance) {
			camera_x_diff = (camera_max_distance - fabs(camera_x_diff))
				* (camera_x_diff > 0.0? 1 : -1);
		}
		if (fabs(camera_y_diff) > camera_tolerance_y) {
			camera_y = camera_y * (1 - camera_f * time.delta) 
				+ objects.physic_objects[0].ypos * camera_f * time.delta;
		}
		glUseProgram(window.render.shader_program);
		glUniform2f(uniforms.camera_pos, camera_x + camera_offset_x,
				camera_y + camera_offset_y);

		update_input(window.window, &input);
		update_input_timers(window.window, &input, &time, &input_timers);
		if (time.delta < 1.0 / 30.0) {
			for (size_t i = 0; i < objects.space; i ++) {
				if (!objects.active[i]) {continue;}
				objects.physic_objects[i].upward_collision = false;
				objects.physic_objects[i].downward_collision = false;
				objects.physic_objects[i].left_collision = false;
				objects.physic_objects[i].right_collision = false;
				update_object_physics(&objects.physic_objects[i], time);
				for (size_t j = 0; j < objects.space; j ++) {
					if (i == j) {continue;}
					if (!objects.active[j]) {continue;}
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
		if (objects.physic_objects[0].downward_collision) {
			if (objects.physic_objects[0].xvel < -0.1) {
				objects.transforms[0].xscale = -fabs(objects.transforms[0].xscale);
			} else if (objects.physic_objects[0].xvel > 0.1) {
				objects.transforms[0].xscale = fabs(objects.transforms[0].xscale);
			}
			if (player_movement.horizontal == SLIDE_AND_PAINT) {
				triggered_animation = 6;
			} else if (player_movement.horizontal == HORIZONTAL_NONE) {
				triggered_animation = 0;
			} else {
				triggered_animation = 1;
			}
		} else if (objects.physic_objects[0].left_collision) {
			objects.transforms[0].xscale = fabs(objects.transforms[0].xscale);
			triggered_animation = 7;
		} else if (objects.physic_objects[0].right_collision) {
			objects.transforms[0].xscale = -fabs(objects.transforms[0].xscale);
			triggered_animation = 7;
		} else {
			if (objects.physic_objects[0].xvel < -0.1) {
				objects.transforms[0].xscale = -fabs(objects.transforms[0].xscale);
			} else {
				objects.transforms[0].xscale = fabs(objects.transforms[0].xscale);
			}
			if (objects.physic_objects[0].yvel < -0.1) {
				if (input.key_s) {
					triggered_animation = 5;
				} else if (player_movement.vertical == VERTICAL_FALL) {
					triggered_animation = 4;
				}
			} else if (objects.physic_objects[0].yvel > 0.1) {
				if (input.key_s) {
					triggered_animation = 6;
				} else if (player_movement.vertical == VERTICAL_FALL) {
					triggered_animation = 4;
				} else if (player_movement.vertical == JUMP) {
					triggered_animation = 2;
				} else if (read_timer(&time, player_movement.flap_cooldown) > 0 && input.key_space) {
					triggered_animation = 3;
				} else if (player_movement.vertical == RISE) {
					triggered_animation = 2;
				} 
			}
		}

		if (current_animation == 3 || current_animation == 5) {
			if (animation_played && objects.animation_index[0] == 0) {
				current_animation = triggered_animation;
				animation_played = false;
			} else if (objects.animation_index[0] == animations[current_animation].count) {
				animation_played = true;
			}
		} else {
			current_animation = triggered_animation;
		}

		if (current_animation == 1) {
			update_animation(&objects, 0, animations[current_animation], time, fabs(objects.physic_objects[0].xvel) * 1.5);
		} else {
			update_animation(&objects, 0, animations[current_animation], time, 1);
		}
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
	free_animations(animations, 2);
	fclose(objects_file);
	fclose(templates_file);
	fclose(animations_file);
	fclose(sounds_file);
	return 0;
}
