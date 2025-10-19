#define STB_IMAGE_IMPLEMENTATION

#include "game.h"

#include "texture_builder.h"

int main(void) {
	Game game = {0};
	setup_game(&game);
	glViewport(0, 0, 800, 600);
	glClearColor(0.0, 0.2, 0.4, 1.0);
	take_screenshot(&game.screenshot, &game);
	while (!glfwWindowShouldClose(game.window.window)) {
		glClear(GL_COLOR_BUFFER_BIT);
		window_update_viewport_size(&game.window, game.uniforms);
		update_game(&game);
		render_update_texture_instances(&game.window.render,
				game.atlas, game.uniforms,
				game.objects.sprite_ids, game.objects.transforms, game.objects.paralax_constant, game.objects.space);
		update_timers(&game.time);
		render_update(game.window.render);
		glfwSwapBuffers(game.window.window);
		glfwPollEvents();
	}
	delete_texture(&game.atlas);
	window_close(&game.window);
	free_animations(game.animations, 8);
	fclose(game.objects_file);
	fclose(game.templates_file);
	fclose(game.animations_file);
	fclose(game.sounds_file);
	return 0;
}
