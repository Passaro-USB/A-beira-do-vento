#ifndef TEXTURE_BUILDER
#define TEXTURE_BUILDER

#include "asset_loader.h"

void build_texture_from_file(Window* window, RenderableTexture* texture,
		TextureRenderUniforms* uniforms, char* path) {
	load_texture_asset_into(texture, path,
			GL_RGBA, GL_UNSIGNED_BYTE);
	uniforms->texture = glGetUniformLocation(window->render.shader_program,
			"texture");
	uniforms->texture_ids = glGetUniformLocation(window->render.shader_program, 
			"ids");
	uniforms->transforms = glGetUniformLocation(window->render.shader_program,
			"transforms");
	uniforms->tiles_per_row = glGetUniformLocation(window->render.shader_program,
				"tiles_per_row");
	uniforms->tile_size = glGetUniformLocation(window->render.shader_program, 
			"tile_size");
	uniforms->height_to_width_ratio = 
		glGetUniformLocation(window->render.shader_program,
					"height_to_width_ratio");
	uniforms->camera_pos = glGetUniformLocation(window->render.shader_program,
				"camera_pos");
	uniforms->paralax_constants = glGetUniformLocation(window->render.shader_program,
				"paralax_constants");
}

void delete_texture(RenderableTexture* texture) {
	glDeleteTextures(1, &texture->texture);
	glDeleteVertexArrays(1, &texture->vao);
	glDeleteBuffers(1, &texture->vbo);
	glDeleteBuffers(1, &texture->ebo);
}

#endif 
