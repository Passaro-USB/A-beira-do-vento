#ifndef GAME_H
#define GAME_H

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdbool.h>
#include <stdio.h>
#include "window.h"
#include "render.h"
#include "shape.h"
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
#include "prop_logic.h"

#define SCREEN_SPACE_BEGIN 1
#define SCREEN_SIZE (40 * GRID_SIZE)

typedef struct GameScreenshot {
	uint64_t objects_file_pos;
	GameObjects objects;
	uint32_t current_screen;
	uint32_t current_interface_screen;
	uint32_t current_animation;
	uint32_t triggered_animation;
	Movement player_movement;
	Camera camera;
	uint32_t objects_offset;
} GameScreenshot;

typedef struct Game {
	Time time;
	Window window;
	Save current_save;
	GameObjects templates;
	GameObjects objects;
	FILE* objects_file;
	FILE* templates_file;
	FILE* background_objects_file;
	FILE* background_templates_file;
	FILE* menu_objects_file;
	FILE* menu_templates_file;
	FILE* animations_file;
	FILE* sounds_file;
	RenderableTexture atlas;
	RenderableTexture background_atlas;
	RenderableTexture menu_atlas;
	InterfaceObjects background_templates;
	InterfaceObjects background_object_layers[6];
	InterfaceObjects menu_templates;
	InterfaceObjects main_menu_objects;
	InterfaceObjects pause_menu_objects;
	TextureRenderUniforms uniforms;
	PlayerInput input;
	PlayerInputTimers input_timers;
	Movement player_movement;
	Collision col;
	Camera camera;
	Animation animations[8];
	PlayerAnimation animation;
	Sound sounds;
	uint32_t current_screen;
	uint32_t current_interface_screen;
	uint32_t current_animation;
	uint32_t triggered_animation;
	Save save;
	GameScreenshot screenshot;
	float last_savepoints_x;
	bool on_main_menu;
	bool on_pause_menu;
	size_t screens_max;
	uint32_t objects_offset;
	uint32_t interface_objects_offset;
	float target_x;
	float target_y;
	float wind_vel_x;
	float wind_vel_y;
	bool is_winding;
	RenderableTexture wind_atlas;
	Transform wind_trasform;
} Game;

void take_screenshot(GameScreenshot* screenshot, Game* game);
void load_screenshot(Game* game, GameScreenshot* screenshot);
void setup_game(Game* game); 
void update_game(Game* game);

#endif 
