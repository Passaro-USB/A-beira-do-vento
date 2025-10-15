#define STB_IMAGE_IMPLEMENTATION
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include "window.h"
#include "render.h"
#include "shape.h"
#include "texture_builder.h"
#include "metadata_loader.h"
#include "time.h"
#include "input.h"
#include "physics.h"
#include "sound.h"
#include "objects.h"
#include "player_movement.h"
#include "camera.h"
#include "player_animation.h"
#include "savefile.h"

#define SCREEN_SPACE_BEGIN 1
#define MAX_SCREENS 4
#define MAX_OBJECTS_PER_SCREEN 8
#define SCREEN_SIZE (40 * GRID_SIZE)

int main(void) {
	Window window = {};
	window_init(&window);
	window.render.shader_program = create_std_program(
			"vertex.glsl", "frag.glsl");

	Save current_save = read_save_state("save");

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
	Camera camera = {
		.offset_x = 0.0,
		.offset_y = -0.1,
		.x = 0,
		.y = 0,
		.fx = 4.0,
		.fy = 1.0,
		.tolerance_x = 0.5,
		.tolerance_y = 0.4,
		.tracking = false,
	};

	Animation animations[8];
	load_animations(animations_file, &animations);
	
	Sound sounds[2] = {0};
	load_sounds(sounds_file, &sounds);
	load_templates(templates_file, &templates);
	load_objects(objects_file, &templates, &objects, 0);
	objects.transforms[0].xscale *= 32.0 / 22.0;
	objects.transforms[0].yscale *= 32.0 / 22.0;
	printf("%f, %f\n", current_save.player_x, current_save.player_y);
	objects.physic_objects[0].xpos = current_save.player_x;
	objects.physic_objects[0].ypos = current_save.player_y;
	camera.x = current_save.player_x;
	camera.y = current_save.player_y / 2;
	uint32_t current_screen = 0;

	uint32_t current_animation = 0;
	uint32_t triggered_animation = 0;
	bool animation_played = false;
	PlayerAnimation animation = {0};

	time.global_timer = glfwGetTime();
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	while (!glfwWindowShouldClose(window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		window_update_viewport_size(&window, uniforms);
		render_update_texture_instances(&window.render,
				atlas, uniforms,
				objects.sprite_ids, objects.transforms, objects.space);
		if (current_screen <= 1 || (objects.physic_objects[0].xpos - SCREEN_SIZE * 0.50 > (current_screen - 1) * SCREEN_SIZE && current_screen < 10)) {
			current_screen++;
			load_objects(objects_file, &templates, &objects, SCREEN_SPACE_BEGIN +
					(current_screen % MAX_SCREENS) * MAX_OBJECTS_PER_SCREEN);
		}
		update_camera(&camera, objects.physic_objects[0], time);
		glUseProgram(window.render.shader_program);
		glUniform2f(uniforms.camera_pos, camera.x + camera.offset_x,
				camera.y + camera.offset_y);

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
		update_player_animation(&animation, &time, &objects, 0, player_movement);
		update_animation(&objects, 0, animations[animation.current_animation], time, animation.speed);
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
	Save save = {
		.player_x = objects.physic_objects[0].xpos,
		.player_y = objects.physic_objects[0].ypos
	};
	printf("%f, %f\n", save.player_x, save.player_y);
	set_save_state(save, "save");
	delete_texture(&atlas);
	window_close(&window);
	free_animations(animations, 2);
	fclose(objects_file);
	fclose(templates_file);
	fclose(animations_file);
	fclose(sounds_file);
	return 0;
}
