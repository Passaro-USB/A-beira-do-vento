#ifndef SAVEFILE_H
#define SAVEFILE_H

#include <stdlib.h>
#include <stdio.h>
#include <stdint.h>

typedef struct Save {
	uint32_t screens_max;
	uint32_t screen_offset;
	uint32_t objects_offset;
	uint32_t interface_screen_offset;
	uint32_t interface_objects_offset;
	float player_x;
	float player_y;
} Save;

void set_save_state(Save save, char* savefile);
Save read_save_state(char* savefile);

#endif
