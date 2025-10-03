#version 440 core

in vec2 texPos;
in vec2 rel_frag_pos;
in flat uint id;

uniform sampler2D texture;
uniform vec2 tile_size;
uniform uint tiles_per_row;

out vec4 fragColor;

void main() {
	vec2 coord = vec2(id - id / tiles_per_row, id / tiles_per_row);
	vec2 pos = coord * tile_size;
	fragColor = texture(texture, pos + texPos * tile_size);
}
