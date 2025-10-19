#ifndef RENDER_H
#define RENDER_H

#ifndef STB_IMAGE_IMPLEMENTATION
#define STB_IMAGE_IMPLEMENTATION
#endif 

#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <stdlib.h>

typedef struct RenderableTexture {
	GLuint texture;
	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	uint32_t index_count;
	uint32_t width;
	uint32_t height;
	uint32_t tiles_per_row;
	float tile_width;
	float tile_height;
} RenderableTexture;

typedef struct TextureRenderUniforms {
	GLuint texture;
	GLuint texture_ids;
	GLuint transforms;
	GLuint tile_size;
	GLuint tiles_per_row;
	GLuint height_to_width_ratio;
	GLuint camera_pos;
	GLuint paralax_constants;
} TextureRenderUniforms;

typedef struct Render {
	GLuint shader_program;
	GLuint vao;
	GLuint vbo;
	GLuint ebo;
	uint32_t index_count;
	size_t count;
} Render;

typedef struct Transform {
	float xpos;
	float ypos;
	float xscale;
	float yscale;
} Transform;

void render_update_texture_instances(Render* render,
	RenderableTexture atlas, TextureRenderUniforms uniforms,
	GLuint* ids, Transform* transforms, float* paralax_constants, size_t count);
void render_update(Render render);

#endif 
