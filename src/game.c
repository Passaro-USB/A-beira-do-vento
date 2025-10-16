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
	screenshot->current_screen = game->current_screen;
	screenshot->current_animation = game->current_animation;
	screenshot->triggered_animation = game->triggered_animation;
	screenshot->objects_file_pos = ftell(game->objects_file); 
	screenshot->player_movement = game->player_movement;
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
	fseek(game->objects_file, screenshot->objects_file_pos, SEEK_SET);
	game->player_movement = screenshot->player_movement;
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

	PlayerInputTimers input_timers = create_input_timers(&game->time);
	Movement player_movement = {0};
	init_movement_timers(&game->time, &player_movement);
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

	load_animations(animations_file, &game->animations);
	
	load_sounds(sounds_file, &game->sounds);
	load_templates(templates_file, &game->templates);
	load_objects(objects_file, &game->templates, &game->objects, 0);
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
	game->objects_file = objects_file;
	game->templates_file = templates_file;
	game->animations_file = animations_file;
	game->sounds_file = sounds_file;
	game->atlas = atlas;
	game->uniforms = uniforms;
	game->input_timers = input_timers;
	game->player_movement = player_movement;
	game->col = col;
	game->current_screen = 0;
	game->camera = camera;
}

void update_game(Game* game) {
	if (game->current_screen <= 1 
			|| (game->objects.physic_objects[0].xpos - SCREEN_SIZE * 0.50 > (game->current_screen - 1) * SCREEN_SIZE && game->current_screen < 10)) {
		game->current_screen++;
		load_objects(game->objects_file, &game->templates, &game->objects, SCREEN_SPACE_BEGIN +
				(game->current_screen % MAX_SCREENS) * MAX_OBJECTS_PER_SCREEN);
	}
	update_camera(&game->camera, game->objects.physic_objects[0], game->time);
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
			for (size_t j = 0; j < game->objects.space; j ++) {
				if (i == j) {continue;}
				if (!game->objects.active[j]) {continue;}
				game->col = check_object_collision(game->time, &game->objects.physic_objects, game->objects.object_colliders,
						i, j);
				if (game->col.colliding) {
					fix_object_collision(game->time, &game->objects.physic_objects[i], game->objects.object_colliders[i], game->col);
				}
			}
			game->objects.transforms[i].xpos = game->objects.physic_objects[i].xpos;
			game->objects.transforms[i].ypos = game->objects.physic_objects[i].ypos;
		}
	}
	read_current_movement(&game->player_movement, &game->time, game->objects.physic_objects[0], game->input, game->input_timers);
	update_player_animation(&game->animation, &game->time, &game->objects, 0, game->player_movement);
	update_animation(&game->objects, 0, game->animations[game->animation.current_animation], game->time, game->animation.speed);
	apply_movement(game->time, &game->objects.physic_objects[0], game->player_movement);
}

