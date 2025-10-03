#ifndef RENDER_ASSET_LOADER_H
#define RENDER_ASSET_LOADER_H

#include <stb_image.h>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include "render.h"
#include <stdlib.h>
#include <stdio.h>
#include <stdbool.h>

void load_texture_asset_into(RenderableTexture* out,
		char* path, GLenum format, GLenum type);
GLuint load_shader_asset(GLenum shader_type, char* path);
GLuint create_std_program(char* vertex_path, char* frag_path);

#endif 
