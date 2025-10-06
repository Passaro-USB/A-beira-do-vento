#ifndef SCREEN_LOADER_H
#define SCREEN_LOADER_H

#include <strings.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include "render.h"
#include "physics.h"
#include "objects.h"

#define GRID_SIZE 0.1

void load_objects(GameObjects* objects, uint32_t offset, char* path);

#endif 
