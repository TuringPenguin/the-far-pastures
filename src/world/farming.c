#include "farming.h"

bool carrot_ready(Crop crop)
{
    return crop.species == CROP_CARROT && crop.growth_days >= CARROT_MATURITY_DAYS;
}

bool plant_carrot(Tile *tile)
{
    if (tile->terrain != TILLED_SOIL || tile->crop.species != CROP_NONE) {
        return false;
    }
    tile->crop = (Crop){ .species = CROP_CARROT };
    return true;
}

bool water_tile(Tile *tile)
{
    if (tile->terrain != TILLED_SOIL || tile->watered) {
        return false;
    }
    tile->watered = true;
    return true;
}

bool harvest_carrot(Tile *tile)
{
    if (carrot_ready(tile->crop)) {
        tile->crop = (Crop){0};
        return true;
    }
    return false;
}
