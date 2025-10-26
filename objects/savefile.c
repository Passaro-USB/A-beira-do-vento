#include "savefile.h"

void set_save_state(Save save, char* savefile) {
	FILE* file = fopen(savefile, "w");
	fwrite(&save.screens_max, sizeof(uint32_t), 1, file);
	fwrite(&save.screen_offset, sizeof(uint32_t), 1, file);
	fwrite(&save.objects_offset, sizeof(uint32_t), 1, file);
	fwrite(&save.interface_screen_offset, sizeof(uint32_t), 1, file);
	fwrite(&save.interface_objects_offset, sizeof(uint32_t), 1, file);
	fwrite(&save.player_x, sizeof(float), 1, file);
	fwrite(&save.player_y, sizeof(float), 1, file);
	fclose(file);
}

Save read_save_state(char* savefile) {
	Save save = {0};
	FILE* file = fopen(savefile, "r");
	if (file == NULL) {
		fclose(file);
		return save;
	} else {
		fread(&save.screens_max, sizeof(uint32_t), 1, file);
		fread(&save.screen_offset, sizeof(uint32_t), 1, file);
		fread(&save.objects_offset, sizeof(uint32_t), 1, file);
		fread(&save.interface_screen_offset, sizeof(uint32_t), 1, file);
		fread(&save.interface_objects_offset, sizeof(uint32_t), 1, file);
		fread(&save.player_x, sizeof(float), 1, file);
		fread(&save.player_y, sizeof(float), 1, file);
		fclose(file);
		return save;
	}
}
