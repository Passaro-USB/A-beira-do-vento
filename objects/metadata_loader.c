#include "metadata_loader.h"

void offset_screens(FILE* file, uint32_t offset) {
	char c;
	for (uint32_t i = 0; i < offset; i += (c == '.' || c == '!')) {
		fread(&c, sizeof(char), 1, file);
	}
}

bool should_autoload_visual(Camera camera, uint32_t screen, float paralax) {
	return screen <= 1 || (camera.x + 2.0 > 2.0 * (screen - 1) * paralax);
}

uint32_t load_objects(FILE* file, GameObjects* templates, GameObjects* objects, uint32_t offset) {
	char c;
	int32_t data[6] = {0}; // type group x y w h 
	uint32_t index = 0;
	uint32_t id = offset;
	bool in_comment = false;
	bool negative = false;
	while (c != EOF && id != objects->first_locked) {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '.') {
			break;
		}

		if (c == '!') {
			objects->first_locked = id;
			break;
		}

		if (c == '-') {
			negative = true;
		}

		if (isdigit(c)) {
			data[index] *= 10;
			data[index] += c - '0';
		} else {
			switch (c) {
				case ',':
					if (negative) {
						data[index] = - data[index];
					}
					index ++;
					negative = false;
					break;
				case ';':
					objects->active[id] = true;
					objects->object_types[id] = data[0];
					objects->object_groups[id] = data[1];
					objects->transforms[id].xpos = data[2] * GRID_SIZE;
					objects->transforms[id].ypos = data[3]  * GRID_SIZE;
					objects->transforms[id].xscale = data[4] * GRID_SIZE;
					objects->transforms[id].yscale = data[5] * GRID_SIZE;
					objects->physic_objects[id].xpos = data[2] * GRID_SIZE;
					objects->physic_objects[id].ypos = data[3] * GRID_SIZE;
					objects->physic_objects[id].xvel = 0.0;
					objects->physic_objects[id].yvel = 0.0;
					objects->physic_objects[id].xacc = 0.0;
					objects->physic_objects[id].yacc = 0.0;
					objects->object_colliders[id].xoffset = data[4] 
						* templates->object_colliders[data[0]].xoffset * GRID_SIZE;
					objects->object_colliders[id].yoffset = data[5] 
						* templates->object_colliders[data[0]].yoffset * GRID_SIZE;
					objects->object_colliders[id].xsize = data[4] *
						templates->object_colliders[data[0]].xsize * GRID_SIZE;
					objects->object_colliders[id].ysize = data[5] *
						templates->object_colliders[data[0]].ysize * GRID_SIZE;
					objects->sprite_ids[id] = templates->sprite_ids[data[0]];
					objects->physic_objects[id].fixed =
						templates->physic_objects[data[0]].fixed;
					objects->physic_objects[id].collidable =
						templates->physic_objects[data[0]].collidable;
					objects->paralax_constant[id] = 
						templates->paralax_constant[data[0]];
					id = (id) % 31 + 1;
					objects->count ++;
					memset(data, 0, 6 * sizeof(uint32_t));
					index = 0;
					break;
				default:
					break;
			}
		}
	} 
	if (id > objects->space) {
		objects->space = id;
	}
	return id - offset;
}

void load_templates(FILE* file, GameObjects* templates) {
	char c;
	uint32_t data[9] = {0}; // id, sprite, fixed, collidable, collider_rel_x, collider_rel_y, collider_rel_w, collider_rel_h, paralax_constant
	uint32_t index = 0;
	bool in_comment = false;
	while (c != EOF) {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '.') {
			break;
		}

		if (isdigit(c)) {
			data[index] *= 10;
			data[index] += c - '0';
		} else {
			switch (c) {
				case ',':
					index ++;
					break;
				case ';':
					templates->object_types[data[0]] = data[0];
					templates->sprite_ids[data[0]] = data[1];
					templates->physic_objects[data[0]].fixed = data[2];
					templates->physic_objects[data[0]].collidable = data[3];
					templates->object_colliders[data[0]].xoffset = data[4] / 100.0;
					templates->object_colliders[data[0]].xoffset = data[5] / 100.0;
					templates->object_colliders[data[0]].xsize = data[6] / 100.0;
					templates->object_colliders[data[0]].ysize = data[7] / 100.0;
					templates->paralax_constant[data[0]] = data[8] / 10.0;
					templates->count ++;
					memset(data, 0, 9 * sizeof(uint32_t));
					index = 0;
					break;
				default:
					break;
			}
		}
	} 
}

void load_interface_objects(FILE* file, InterfaceObjects* templates, InterfaceObjects* layers, uint32_t count, uint32_t offset) {
	char c;
	int32_t data[6] = {0}; // type group x y w h 
	uint32_t index = 0;
	uint32_t id[6] = {0};
	for (int i =0; i < 6; i ++) {id[i] = offset;}
	bool in_comment = false;
	bool negative = false;
	while (c != EOF) {
		fread(&c, sizeof(char), 1, file);

		for (int i = 0; i < count; i ++) {
			if (id[i] == layers[i].first_locked) {
				break;
			}
		}

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '!') {
			for (int i = 0; i < count; i ++) {
				layers[i].first_locked = id[i];
			}
			break;
		}

		if (c == '.') {
			break;
		}

		if (c == '-') {
			negative = true;
		}

		if (isdigit(c)) {
			data[index] *= 10;
			data[index] += c - '0';
		} else {
			switch (c) {
				case ',':
					if (negative) {
						data[index] = - data[index];
					}
					index ++;
					negative = false;
					break;
				case ';':
					layers[data[1]].object_types[id[data[1]]] = data[0];
					layers[data[1]].object_groups[id[data[1]]] = data[1];
					layers[data[1]].transforms[id[data[1]]].xpos = data[2] * GRID_SIZE;
					layers[data[1]].transforms[id[data[1]]].ypos = data[3]  * GRID_SIZE;
					layers[data[1]].transforms[id[data[1]]].xscale = data[4] * GRID_SIZE;
					layers[data[1]].transforms[id[data[1]]].yscale = data[5] * GRID_SIZE;
					layers[data[1]].sprite_ids[id[data[1]]] = templates->sprite_ids[data[0]];
					layers[data[1]].paralax_constant[id[data[1]]] = 
						templates->paralax_constant[data[0]];
					id[data[1]] ++;
					if (id[data[1]] > layers[data[1]].space) {
						layers[data[1]].space = id[data[1]];
					}
					layers[data[1]].count ++;
					memset(data, 0, 6 * sizeof(uint32_t));
					index = 0;
					break;
				default:
					break;
			}
		}
	} 
}

void load_interface_templates(FILE* file, InterfaceObjects* templates) {
	char c;
	uint32_t data[3] = {0}; // id, sprite, paralax_constant
	uint32_t index = 0;
	bool in_comment = false;
	while (c != EOF) {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '.') {
			break;
		}

		if (isdigit(c)) {
			data[index] *= 10;
			data[index] += c - '0';
		} else {
			switch (c) {
				case ',':
					index ++;
					break;
				case ';':
					templates->object_types[data[0]] = data[0];
					templates->sprite_ids[data[0]] = data[1];
					templates->paralax_constant[data[0]] = data[2] / 10.0;
					templates->count ++;
					memset(data, 0, 3 * sizeof(uint32_t));
					index = 0;
					break;
				default:
					break;
			}
		}
	} 
}


void load_animations(FILE* file, Animation* animation) {
	char c;
	uint32_t index = 0;
	animation[0].sprites = malloc(sizeof(uint32_t));
	animation[0].durations = malloc(sizeof(float));
	*animation[0].sprites = 0;
	*animation[0].durations = 0;
	animation[0].count = 0;
	uint32_t count = 0;
	bool in_comment = false;
	bool id_read = false;
	while (c != EOF) {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '.') {
			break;
		}

		if (isdigit(c)) {
			if (!id_read) {
				animation[count].id *= 10;
				animation[count].id += c - '0';
			} else if (index % 2 == 0) {
				animation[count].sprites[animation[count].count]
					*= 10;
				animation[count].sprites[animation[count].count]
					+= c - '0';
			} else {
				animation[count].durations[animation[count].count]
					*= 10;
				animation[count].durations[animation[count].count]
					+= c - '0';
			}
		} else {
			switch (c) {
				case ',':
					if (id_read) {
						index ++;
					} else {
						id_read = true;
						break;
					}
					if (index % 2 == 1) {
						break;
					}
					animation[count].count ++;
					animation[count].sprites = 
						realloc(animation[count].sprites,
							(animation[count].count + 1) * sizeof(uint32_t));
					animation[count].durations
						= realloc(animation[count].durations,
							(animation[count].count + 1) * sizeof(float));
					animation[count].sprites[animation[count].count] = 0;
					animation[count].durations[animation[count].count] = 0;
					break;
				case ';':
					index = 0;
					count++;
					animation[count].sprites = malloc(sizeof(uint32_t));
					animation[count].durations = malloc(sizeof(float));
					*animation[count].sprites = 0;
					*animation[count].durations = 0;
					animation[count].count = 0;
					id_read = false;
					break;
				default:
					break;
			}
		}
	} 
}

void free_animations(Animation* animations, size_t count) {
	for (size_t i = 0; i < count; i++) {
		free(animations[i].sprites);
		free(animations[i].durations);
	}
}

void load_sounds(FILE* file, Sound* sounds) {
	char c;
	char buffer[16] = {0};
	uint32_t buffer_len = 0;
	uint32_t count = 0;
	bool in_comment = false;
	bool id_read = false;
	bool in_string = false;
	while (c != EOF) {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = true;
			continue;
		} else if (c == '\n') {
			in_comment = false;
			continue;
		} else if (in_comment) {
			continue;
		}

		if (c == '\"') {
			in_string = !in_string;
			continue;
		}

		if (!in_string && c == '.') {
			break;
		}

		if (isdigit(c)) {
			if (!id_read) {
				sounds[count].id *= 10;
				sounds[count].id += c - '0';
			} else {
				buffer[buffer_len++] = c;
			}
		} else if (in_string) {
			buffer[buffer_len++] = c;
		} else {
			switch (c) {
				case ',':
					id_read = true;
					buffer_len = 0;
					memset(buffer, 0, 16 * sizeof(char));
					break;
				case ';':
					printf("%i - '%s'\n", sounds[count].id, buffer);
					count++;
					id_read = false;
					break;
				default:
					break;
			}
		}
	} 
}
