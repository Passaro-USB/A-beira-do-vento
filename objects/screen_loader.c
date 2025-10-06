#include "screen_loader.h"

void load_objects(GameObjects* objects, uint32_t offset, char* path) {
	FILE* file = fopen(path, "r");
	if (file == NULL) {
		printf("Could not find %s\n", path);
	}
	char c;
	int32_t data[6] = {0};
	uint32_t index = 0;
	uint32_t id = offset;
	bool in_comment = false;
	bool negative = false;
	while (c != EOF && c != '.') {
		fread(&c, sizeof(char), 1, file);

		if (c == '#') {
			in_comment = !in_comment;
			continue;
		} else if (in_comment) {
			continue;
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
					objects->transforms[id].xpos = data[0] * GRID_SIZE;
					objects->transforms[id].ypos = data[1]  * GRID_SIZE;
					objects->transforms[id].xscale = data[2] * GRID_SIZE;
					objects->transforms[id].yscale = data[3] * GRID_SIZE;
					objects->physic_objects[id].xpos = data[0] * GRID_SIZE;
					objects->physic_objects[id].ypos = data[1] * GRID_SIZE;
					objects->object_colliders[id].xsize = data[2] * GRID_SIZE;
					objects->object_colliders[id].ysize = data[3] * GRID_SIZE;
					objects->sprite_ids[id] = data[4];
					objects->physic_objects[id].bounce = data[5];
					id ++;
					objects->count ++;
					memset(data, 0, 5 * sizeof(uint32_t));
					index = 0;
					break;
				default:
					break;
			}
		}
	}
	//objects->count ++;
	fclose(file);
}

