#include "shape.h"

void make_square_shape_array(uint32_t* index_count, GLuint* vao,
				GLuint* vbo, GLuint* eao) {
	glGenVertexArrays(1, vao);
	glBindVertexArray(*vao);
	glGenBuffers(1, vbo);
	glBindBuffer(GL_ARRAY_BUFFER, *vbo);
	float vertices[] = {
		-1.0, 1.0,
		1.0, 1.0,
		1.0, -1.0,
		-1.0, -1.0
	};
	glBufferData(GL_ARRAY_BUFFER, sizeof(vertices), vertices, GL_STATIC_DRAW);
	glGenBuffers(1, eao);
	glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, *eao);
	uint32_t indices[] = {0, 1, 2, 2, 3, 0};

	*index_count = 6;
	glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(indices),
			indices, GL_STATIC_DRAW);
	glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 2 * sizeof(float), NULL);
	glEnableVertexAttribArray(0);
}
