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
		if (glfwGetKey(game.window.window, GLFW_KEY_ESCAPE) == GLFW_PRESS) {
			game.on_pause_menu = true;
		}
		if (!game.on_main_menu && !game.on_pause_menu) {
			update_game(&game);
		}
		for (int i=0; i < 5; i ++) {
			render_update_texture_instances(&game.window.render,
					game.background_atlas, game.uniforms,
					game.background_object_layers[i].sprite_ids,
					game.background_object_layers[i].transforms,
					game.background_object_layers[i].paralax_constant,
					game.background_object_layers[i].space);
			render_update(game.window.render);
		}
		render_update_texture_instances(&game.window.render,
				game.atlas, game.uniforms,
				game.objects.sprite_ids, game.objects.transforms, game.objects.paralax_constant, game.objects.space);
		render_update(game.window.render);
		render_update_texture_instances(&game.window.render,
				game.background_atlas, game.uniforms,
				game.background_object_layers[5].sprite_ids,
				game.background_object_layers[5].transforms,
				game.background_object_layers[5].paralax_constant,
				game.background_object_layers[5].space);
		if (game.on_main_menu) {
			render_update_texture_instances(&game.window.render,
					game.menu_atlas, game.uniforms,
					game.main_menu_objects.sprite_ids,
					game.main_menu_objects.transforms,
					game.main_menu_objects.paralax_constant,
					game.main_menu_objects.space);
		} else if (game.on_pause_menu) {
			render_update_texture_instances(&game.window.render,
					game.menu_atlas, game.uniforms,
					game.pause_menu_objects.sprite_ids,
					game.pause_menu_objects.transforms,
					game.pause_menu_objects.paralax_constant,
					game.pause_menu_objects.space);
		}
		render_update(game.window.render);
		update_timers(&game.time);
		render_update(game.window.render);
		glfwSwapBuffers(game.window.window);
		glfwPollEvents();
	}
	delete_texture(&game.atlas);
	delete_texture(&game.background_atlas);
	delete_texture(&game.menu_atlas);
	window_close(&game.window);
	free_animations(game.animations, 8);
	fclose(game.objects_file);
	fclose(game.templates_file);
	fclose(game.background_objects_file);
	fclose(game.background_templates_file);
	fclose(game.menu_objects_file);
	fclose(game.menu_templates_file);
	fclose(game.animations_file);
	fclose(game.sounds_file);
	return 0;
}
