#ifndef WORLD_FARMING_H
#define WORLD_FARMING_H

#include "terrain.h"

enum { CARROT_MATURITY_DAYS = 6 };

bool carrot_ready(Crop crop);
bool plant_carrot(Tile *tile);
bool water_tile(Tile *tile);
bool harvest_carrot(Tile *tile);

#endif
