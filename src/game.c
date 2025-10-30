#include "game.h"

void take_screenshot(GameScreenshot* screenshot, Game* game) {
	memcpy(&screenshot->objects.physic_objects, &game->objects.physic_objects, sizeof(PhysicsObject) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.object_colliders, &game->objects.object_colliders, sizeof(Collider) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.transforms, &game->objects.transforms, sizeof(Transform) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.animation_index, &game->objects.animation_index, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.sprite_ids, &game->objects.sprite_ids, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.object_types, &game->objects.object_types, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.object_groups, &game->objects.object_groups, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.active, &game->objects.active, sizeof(bool) * OBJECT_GROUP_SIZE);
	memcpy(&screenshot->objects.animation_timers, &game->objects.animation_timers, sizeof(float) * OBJECT_GROUP_SIZE);
	screenshot->camera = game->camera;
	screenshot->objects.count = game->objects.count;
	screenshot->objects.space = game->objects.space;
	screenshot->current_screen = game->current_screen;
	screenshot->current_animation = game->current_animation;
	screenshot->triggered_animation = game->triggered_animation;
	screenshot->objects_file_pos = ftell(game->objects_file); 
	screenshot->player_movement = game->player_movement;
	screenshot->objects_offset = game->objects_offset;
}

void load_screenshot(Game* game, GameScreenshot* screenshot) {
	for (int i = 0; i < MAX_TIMERS; i++) {game->time.timers[i].value = 0.0;}
	memcpy(&game->objects.physic_objects, &screenshot->objects.physic_objects, sizeof(PhysicsObject) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.object_colliders, &screenshot->objects.object_colliders, sizeof(Collider) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.transforms, &screenshot->objects.transforms, sizeof(Transform) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.animation_index, &screenshot->objects.animation_index, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.sprite_ids, &screenshot->objects.sprite_ids, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.object_types, &screenshot->objects.object_types, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.object_groups, &screenshot->objects.object_groups, sizeof(uint32_t) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.active, &screenshot->objects.active, sizeof(bool) * OBJECT_GROUP_SIZE);
	memcpy(&game->objects.animation_timers, &screenshot->objects.animation_timers, sizeof(float) * OBJECT_GROUP_SIZE);
	game->camera = screenshot->camera;
	game->objects.count = screenshot->objects.count;
	game->objects.space = screenshot->objects.space;
	game->current_screen = screenshot->current_screen;
	game->current_animation = screenshot->current_animation;
	game->triggered_animation = screenshot->triggered_animation;
	game->player_movement = screenshot->player_movement;
	game->objects_offset = screenshot->objects_offset;
	game->objects.physic_objects[0].xacc = 0;
	game->objects.physic_objects[0].yacc = 0;
	game->objects.physic_objects[0].xvel = 0;
	game->objects.physic_objects[0].yvel = 0;
	fseek(game->objects_file, screenshot->objects_file_pos, SEEK_SET);
}

void setup_game(Game* game) {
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
	FILE* background_objects_file = fopen("background_objects", "r");
	if (background_objects_file == NULL) {
		printf("Could not find background objects file\n");
	}
	FILE* background_templates_file = fopen("background_templates", "r");
	if (background_templates_file == NULL) {
		printf("Could not find background templates file\n");
	}
	FILE* menu_objects_file = fopen("menu_objects", "r");
	if (menu_objects_file == NULL) {
		printf("Could not find menu objects file\n");
	}
	FILE* menu_templates_file = fopen("menu_templates", "r");
	if (menu_templates_file == NULL) {
		printf("Could not find menu templates file\n");
	}
	FILE* animations_file = fopen("animations", "r");
	if (animations_file == NULL) {
		printf("Could not find animations file\n");
	}
	FILE* sounds_file = fopen("sounds", "r");
	if (sounds_file == NULL) {
		printf("Could not find sounds file\n");
	}

	RenderableTexture atlas = {.tiles_per_row = 4, .tile_width = 0.25, .tile_height = 1.0 / 8.0};
	RenderableTexture background_atlas = {.tiles_per_row = 6, .tile_width = 1.0 / 6.0, .tile_height = 1.0 / 10.0};
	RenderableTexture menu_atlas = {.tiles_per_row = 1, .tile_width = 1.0, .tile_height = 1.0 / 6.0};
	RenderableTexture wind_atlas = {.tiles_per_row = 3, .tile_width = 1.0 / 3.0, .tile_height = 1.0};
	TextureRenderUniforms uniforms = {};
	build_texture_from_file(&window, &atlas, &uniforms,
			"atlas.png");
	build_texture_from_file(&window, &background_atlas, &uniforms,
			"background_atlas.png");
	build_texture_from_file(&window, &menu_atlas, &uniforms,
			"menu_atlas.png");
	build_texture_from_file(&window, &wind_atlas, &uniforms,
			"wind.png");
	glUseProgram(window.render.shader_program);
	glUniform1f(uniforms.height_to_width_ratio, 600.0 / 800.0);
	glUniform2f(uniforms.camera_pos, 0.0, 0.0);
	glUniform2f(uniforms.tile_size, atlas.tile_width, atlas.tile_height);

	make_square_shape_array(&atlas.index_count,
			&atlas.vao, &atlas.vbo, &atlas.ebo);
	background_atlas.vao = atlas.vao;
	background_atlas.vbo = atlas.vbo;
	background_atlas.ebo = atlas.ebo;
	background_atlas.index_count = atlas.index_count;
	menu_atlas.vao = atlas.vao;
	menu_atlas.vbo = atlas.vbo;
	menu_atlas.ebo = atlas.ebo;
	menu_atlas.index_count = atlas.index_count;
	wind_atlas.vao = atlas.vao;
	wind_atlas.vbo = atlas.vbo;
	wind_atlas.ebo = atlas.ebo;
	wind_atlas.index_count = atlas.index_count;

	PlayerInputTimers input_timers = create_input_timers(&game->time);
	Movement player_movement = {0};
	init_movement_timers(&game->time, &player_movement);
	Collision col;
	Camera camera = {
		.offset_x = 0.2,
		.offset_y = -0.1,
		.x = 0,
		.y = 0,
		.fx = 4.0,
		.fy = 1.0,
		.tolerance_x = 0.5,
		.tolerance_y = 0.4,
		.tracking = false,
		.fixed = false,
	};

	load_animations(animations_file, &game->animations);
	
	load_sounds(sounds_file, &game->sounds);
	load_templates(templates_file, &game->templates);
	game->objects.first_locked = -1;
	load_objects(objects_file, &game->templates, &game->objects, 0);
	offset_screens(objects_file, current_save.screen_offset);
	offset_screens(background_objects_file, current_save.interface_screen_offset);
	load_interface_templates(background_templates_file, &game->background_templates);
	//load_interface_objects(background_objects_file, &game->background_templates, game->background_object_layers, 0);
	load_interface_templates(menu_templates_file, &game->menu_templates);
	load_interface_objects(menu_objects_file, &game->menu_templates, &game->main_menu_objects, 1, 0);
	load_interface_objects(menu_objects_file, &game->menu_templates, &game->pause_menu_objects, 1, 0);
	game->objects.transforms[0].xscale *= 32.0 / 22.0;
	game->objects.transforms[0].yscale *= 32.0 / 22.0;
	printf("%f, %f\n", current_save.player_x, current_save.player_y);
	game->objects.physic_objects[0].xpos = current_save.player_x;
	game->objects.physic_objects[0].ypos = current_save.player_y;
	camera.x = current_save.player_x;
	camera.y = current_save.player_y / 2;
	game->time.global_timer = glfwGetTime();
	game->window = window;
	game->current_save = current_save;
	game->objects_offset = current_save.objects_offset;
	if (game->objects_offset == 0) {
		game->objects_offset = 1;
		game->current_save.objects_offset = game->objects_offset;
	}
	game->save = game->current_save;
	game->objects_file = objects_file;
	game->background_objects_file = background_objects_file;
	game->templates_file = templates_file;
	game->animations_file = animations_file;
	game->sounds_file = sounds_file;
	game->wind_atlas = wind_atlas;
	game->menu_atlas = menu_atlas;
	game->background_atlas = background_atlas;
	game->atlas = atlas;
	game->uniforms = uniforms;
	game->input_timers = input_timers;
	game->player_movement = player_movement;
	game->col = col;
	game->current_screen = 0;
	game->current_interface_screen = 0;
	game->camera = camera;
	game->on_main_menu = true;
	game->wind_vel_x = 2.0;
}

void update_game(Game* game) {
	if (should_autoload_visual(game->camera, game->current_screen, 1.0)) {
		game->current_screen++;
		uint32_t n = load_objects(game->objects_file, &game->templates, &game->objects, 
				game->objects_offset);
		game->objects_offset = 1 + (game->objects_offset + n - 1) % (OBJECT_GROUP_SIZE - 1);
		if (game->objects_offset == game->objects.first_locked) {
			game->current_screen--;
		} 	
	}
	
	if (should_autoload_visual(game->camera, game->current_interface_screen, 100.0)) {
		game->current_interface_screen++;
		load_interface_objects(game->background_objects_file,
				&game->background_templates,
				game->background_object_layers, 6,
				(game->current_interface_screen % 2) * 8);
	}
	if (!game->camera.fixed) {
		update_camera(&game->camera, game->objects.physic_objects[0].xpos,
				game->objects.physic_objects[0].ypos, game->time);
	} else {
		update_camera(&game->camera, game->target_x, game->target_y, game->time);
	}
	glUseProgram(game->window.render.shader_program);
	glUniform2f(game->uniforms.camera_pos, game->camera.x + game->camera.offset_x,
			game->camera.y + game->camera.offset_y);

	update_input(game->window.window, &game->input);
	update_input_timers(game->window.window, &game->input, &game->time, &game->input_timers);
	if (game->time.delta < 1.0 / 30.0) {
		for (size_t i = 0; i < game->objects.space; i ++) {
			if (!game->objects.active[i]) {continue;}
			game->objects.physic_objects[i].upward_collision = false;
			game->objects.physic_objects[i].downward_collision = false;
			game->objects.physic_objects[i].left_collision = false;
			game->objects.physic_objects[i].right_collision = false;
			update_object_physics(&game->objects.physic_objects[i], game->time);
			game->objects.physic_objects[i].x_indirect_vel = 0;
			game->objects.physic_objects[i].y_indirect_vel = 0;
			if (!game->objects.physic_objects[i].fixed && game->is_winding) {
				game->objects.physic_objects[i].x_indirect_vel = game->wind_vel_x;
				game->objects.physic_objects[i].y_indirect_vel = game->wind_vel_y;
			}
			for (size_t j = 0; j < game->objects.space; j ++) {
				if (i == j) {continue;}
				if (!game->objects.active[j]) {continue;}
				game->col = check_object_collision(game->time, &game->objects.physic_objects, game->objects.object_colliders,
						i, j);
				if (game->col.colliding) {
					fix_object_collision(game->time, &game->objects.physic_objects[i], game->objects.object_colliders[i], game->col);
					if (game->objects.physic_objects[game->col.a_id].left_collision 
							&& game->objects.physic_objects[game->col.a_id].xvel <= 0.0) {
						game->objects.physic_objects[game->col.a_id].y_indirect_vel +=
							game->objects.physic_objects[game->col.b_id].yvel;
					} else if (game->objects.physic_objects[game->col.a_id].right_collision 
							&& game->objects.physic_objects[game->col.a_id].xvel >= 0.0) {
						game->objects.physic_objects[game->col.a_id].y_indirect_vel +=
							game->objects.physic_objects[game->col.b_id].yvel;
					} 
					if (game->objects.physic_objects[game->col.a_id].upward_collision 
							&& game->objects.physic_objects[game->col.a_id].yvel >= 0.0) {
						game->objects.physic_objects[game->col.a_id].x_indirect_vel +=
							game->objects.physic_objects[game->col.b_id].xvel;
					} else if (game->objects.physic_objects[game->col.a_id].downward_collision 
							&& game->objects.physic_objects[game->col.a_id].yvel <= 0.0) {
						game->objects.physic_objects[game->col.a_id].x_indirect_vel +=
							game->objects.physic_objects[game->col.b_id].xvel;
					}
					if (game->objects.object_types[game->col.a_id] == 0) {
						if (game->objects.object_types[game->col.b_id] == 3 ||
								game->objects.object_types[game->col.b_id] == 4 ||
								game->objects.object_types[game->col.b_id] == 5 ||
								game->objects.object_types[game->col.b_id] == 6) {
							load_screenshot(game, &game->screenshot);
						} else if (game->objects.object_types[game->col.b_id] == 7 &&
								game->objects.physic_objects[game->col.b_id].xpos > game->last_savepoints_x) {
							game->last_savepoints_x = game->objects.physic_objects[game->col.b_id].xpos;
							game->save.player_x = game->objects.physic_objects[game->col.a_id].xpos;
							game->save.player_y = game->objects.physic_objects[game->col.a_id].ypos;
							game->objects.active[game->col.b_id] = false;
							game->objects.transforms[game->col.b_id].xscale = 0;
							game->objects.transforms[game->col.b_id].yscale = 0;
							game->current_save.objects_offset = game->objects_offset;
							set_save_state(game->save, "save");
							take_screenshot(&game->screenshot, game);
						} else if (game->objects.object_types[game->col.b_id] == 8 &&
								game->objects.physic_objects[game->col.a_id].downward_collision &&
								!(game->objects.physic_objects[game->col.a_id].left_collision ||
									game->objects.physic_objects[game->col.a_id].right_collision)) {
							game->objects.physic_objects[game->col.a_id].yvel = 1.8 * 1.35;
						} else if (game->objects.object_types[game->col.b_id] == 9) {
							if (game->objects.object_groups[game->col.b_id] == 1) {
								game->objects.physic_objects[0].xpos = 0;
								game->objects.physic_objects[0].ypos = 0;
								game->objects.physic_objects[0].xvel = 0;
								game->objects.physic_objects[0].yvel = 0;
								game->objects.physic_objects[0].xacc = 0;
								game->objects.physic_objects[0].yacc = 0;
								game->camera.x = 0;
								game->camera.y = 0;
								game->objects.space = 1;
								game->objects.count = 1;
								game->objects_offset = 1;
								game->current_screen = 0;
								game->current_interface_screen = 0;
								game->save.screen_offset = 2;
								game->current_save.screen_offset = 2;
								game->current_save.interface_screen_offset = 2;
								game->save.interface_screen_offset = 2;
								game->objects.first_locked = (uint32_t)-1;
								game->camera.fixed = false;
								game->camera.fx = 4.0;
								game->camera.fy = 1.0;
								game->is_winding = false;
							} else if (game->objects.object_groups[game->col.b_id] == 2) {
								game->target_x = 370.0f * GRID_SIZE;
								game->target_y = 0.0f * GRID_SIZE;
								game->camera.fx = 0.7;
								game->camera.fy = 0.7;
								game->camera.fixed = true;
							
							} else if (game->objects.object_groups[game->col.b_id] == 3) {
								game->objects.physic_objects[0].xpos = 0;
								game->objects.physic_objects[0].ypos = 1.1;
								game->camera.x = 0;
								game->camera.y = 0.5;
								game->objects.space = 1;
								game->objects.count = 1;
								game->objects_offset = 0;
								game->current_screen = 0;
								game->current_interface_screen = 0;
								game->save.screen_offset = 21;
								game->current_save.screen_offset = 21;
								game->current_save.interface_screen_offset = 4;
								game->save.interface_screen_offset = 4;
								for (int i = 0; i < 6; i++) {
									game->background_object_layers[i].first_locked = (uint32_t)-1;
									game->background_object_layers[i].space = 1;
									game->background_object_layers[i].count = 1;
								}
								game->last_savepoints_x = 0;
								game->objects.first_locked = (uint32_t)-1;
								game->camera.fixed = false;
								game->camera.fx = 4.0;
								game->camera.fy = 1.0;
								game->is_winding = false;

							} else if (game->objects.object_groups[game->col.b_id] == 4) {
								game->is_winding = true;
							}

							on_trigger_activation(&game->objects, game->col);
							game->objects.active[game->col.b_id] = false;
						} else if (game->objects.object_types[game->col.b_id] == 10 &&
								game->player_movement.painting) {
							on_trigger_activation(&game->objects, game->col);
							game->objects.active[game->col.b_id] = false;
						}
					} 	
				}
			}
			game->objects.transforms[i].xpos = game->objects.physic_objects[i].xpos;
			game->objects.transforms[i].ypos = game->objects.physic_objects[i].ypos;
			game->objects.physic_objects[i].facing_left =
				game->objects.transforms[i].xscale < 0.0;
		}
	}
	if (game->objects.physic_objects[0].ypos < -50.0 * 0.075) {
		load_screenshot(game, &game->screenshot);
	}
	read_current_movement(&game->player_movement, &game->time, game->objects.physic_objects[0], game->input, game->input_timers);
	update_player_animation(&game->animation, &game->time, &game->objects, 0, game->player_movement);
	update_animation(&game->objects, 0, game->animations[game->animation.current_animation], game->time, game->animation.speed);
	apply_movement(game->time, &game->objects.physic_objects[0], game->player_movement);
}

