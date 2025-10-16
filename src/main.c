#define STB_IMAGE_IMPLEMENTATION

#include "game.h"

#include "texture_builder.h"

int main(void) {
	Game game = {0};
	GameScreenshot screenshot = {0};
	setup_game(&game);
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	take_screenshot(&screenshot, &game);
	while (!glfwWindowShouldClose(game.window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		window_update_viewport_size(&game.window, game.uniforms);
		update_game(&game);
		render_update_texture_instances(&game.window.render,
				game.atlas, game.uniforms,
				game.objects.sprite_ids, game.objects.transforms, game.objects.space);
		if (game.objects.physic_objects[0].ypos < -90.0 * 0.075) {
			load_screenshot(&game, &screenshot);
		}
		update_timers(&game.time);
		render_update(game.window.render);
		glfwSwapBuffers(game.window.window);
		glfwPollEvents();
	}
	game.save.player_x = game.objects.physic_objects[0].xpos;
	game.save.player_y = game.objects.physic_objects[0].ypos;
	printf("%f, %f\n", game.save.player_x, game.save.player_y);
	set_save_state(game.save, "save");
	delete_texture(&game.atlas);
	window_close(&game.window);
	free_animations(game.animations, 8);
	fclose(game.objects_file);
	fclose(game.templates_file);
	fclose(game.animations_file);
	fclose(game.sounds_file);
	return 0;
}
