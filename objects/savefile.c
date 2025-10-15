#include "savefile.h"

void set_save_state(Save save, char* savefile) {
	FILE* file = fopen(savefile, "w");
	fwrite(&save.player_x, sizeof(float), 1, file);
	fwrite(&save.player_y, sizeof(float), 1, file);
	fclose(file);
}

Save read_save_state(char* savefile) {
	Save save = {0};
	FILE* file = fopen(savefile, "r");
	if (file == NULL) {
		printf("wah wah!!!");
		fclose(file);
		return save;
	} else {
		fread(&save.player_x, sizeof(float), 1, file);
		fread(&save.player_y, sizeof(float), 1, file);
		fclose(file);
		return save;
	}
}
