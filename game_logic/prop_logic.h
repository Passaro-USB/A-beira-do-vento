#ifndef PROP_LOGIC_H
#define PROP_LOGIC_H

#include "objects.h"
#include "physics.h"

void on_player_collision(GameObjects* objects, Collision collision);
void on_trigger_activation(GameObjects* objects, Collision collision);

#endif 

