#include "asset_loader.h"

void load_texture_asset_into(RenderableTexture* out, char* path, GLenum format, GLenum type) {
	int channels;
	stbi_set_flip_vertically_on_load(true);
	unsigned char* data = stbi_load(path, &out->width, &out->height, &channels, 0);
	if (data == NULL) {
		printf("Could not open '%s'", path);
		return;
	}
	if (stbi_failure_reason()) {
		printf("STB failure: %s\n", stbi_failure_reason());
		return;
	}
	glGenTextures(1, &out->texture);
	glBindTexture(GL_TEXTURE_2D, out->texture);
	glTexImage2D(GL_TEXTURE_2D, 0, channels, out->width, out->height,
			0, format, type, data);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER,
			GL_LINEAR_MIPMAP_LINEAR);
	glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
	glGenerateMipmap(GL_TEXTURE_2D);
	stbi_image_free(data);
}

GLuint load_shader_asset(GLenum shader_type, char* path) {
	FILE* file = fopen(path, "r");
	if (file == NULL) {
		printf("Could not open '%s'\n", path);
		return -1;
	}
	fseek(file, 0, SEEK_END);
	size_t size = ftell(file);
	fseek(file, 0, SEEK_SET);
	char* source = calloc(size, sizeof(char));
	fread(source, sizeof(char), size, file);
	fclose(file);
	GLuint shader = glCreateShader(shader_type);
	glShaderSource(shader, 1, &source, &size);
	glCompileShader(shader);
	free(source);
	
	GLenum res;
	char message[256];
	glGetShaderiv(shader, GL_COMPILE_STATUS, &res);
	if (res == GL_FALSE) {
		glGetShaderInfoLog(shader, 256, NULL, message);
		printf("Could not compile %s: %s\n", path, message);
	}

	return shader;
}

GLuint create_std_program(char* vertex_path, char* frag_path) {
	GLuint vertex_shader = load_shader_asset(GL_VERTEX_SHADER, vertex_path);
	GLuint frag_shader = load_shader_asset(GL_FRAGMENT_SHADER, frag_path);
	GLuint program = glCreateProgram();
	glAttachShader(program, vertex_shader);
	glAttachShader(program, frag_shader);
	glLinkProgram(program);
	glDeleteShader(vertex_shader);
	glDeleteShader(frag_shader);
	return program;
}
