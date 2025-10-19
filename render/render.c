#include "render.h"

void render_update_texture_instances(Render* render,
	RenderableTexture atlas, TextureRenderUniforms uniforms,
	GLuint* ids, Transform* transforms, float* paralax_constants, size_t count) {
	render->vao = atlas.vao;
	render->ebo = atlas.ebo;
	render->vbo = atlas.vbo;
	render->index_count = atlas.index_count;
	render->count = count;
	glUseProgram(render->shader_program);
	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, atlas.texture);
	glUniform1i(uniforms.texture, 0);
	glUniform1uiv(uniforms.texture_ids, count, ids);
	glUniform4fv(uniforms.transforms, count, (float*)transforms);
	glUniform1fv(uniforms.paralax_constants, count, paralax_constants);
	glUniform2f(uniforms.tile_size, atlas.tile_width, atlas.tile_height);
	glUniform1ui(uniforms.tiles_per_row, atlas.tiles_per_row);

}

void render_update(Render render) {
	glUseProgram(render.shader_program);
	glBindVertexArray(render.vao);
	glDrawElementsInstanced(GL_TRIANGLES, render.index_count, GL_UNSIGNED_INT,
			0, render.count);
	glUseProgram(0);
}
