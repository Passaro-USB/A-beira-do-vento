#ifndef METADATA_LOADER_H
#define METADATA_LOADER_H

#include <strings.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "render.h"
#include "camera.h"
#include "physics.h"
#include "objects.h"
#include "animation.h"
#include "sound.h"

#define GRID_SIZE 0.025

void offset_screens(FILE* file, uint32_t offset);
bool should_autoload_visual(Camera camera, uint32_t screen, float paralax);
uint32_t load_objects(FILE* file, GameObjects* templates, GameObjects* objects, uint32_t offset);
void load_templates(FILE* file, GameObjects* templates);
void load_interface_objects(FILE* file, InterfaceObjects* templates, InterfaceObjects* layers, uint32_t count, uint32_t offset);
void load_interface_templates(FILE* file, InterfaceObjects* templates);
void load_animations(FILE* file, Animation* animations);
void free_animations(Animation* animations, size_t count);
void load_sounds(FILE* file, Sound* sounds);

#endif 
