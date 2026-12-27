#include "world/farming.h"
#include <stdio.h>

// Keep the actions and checks active in release builds.
#define CHECK(expr) do { \
    if (!(expr)) { \
        fprintf(stderr, "Line %d failed: %s\n", __LINE__, #expr); \
        return 1; \
    } \
} while (0)

int main(void)
{
    Tile grass = {0};
    Tile pond = { .terrain = WATER };
    CHECK(!plant_carrot(&grass));
    CHECK(!water_tile(&grass));
    CHECK(grass.terrain == GRASS && !grass.watered && grass.crop.species == CROP_NONE);
    CHECK(!plant_carrot(&pond));
    CHECK(!water_tile(&pond));
    CHECK(pond.terrain == WATER && !pond.watered && pond.crop.species == CROP_NONE);
    CHECK(!harvest_carrot(&grass));
    CHECK(!harvest_carrot(&pond));

    Tile plots[2] = {0};
    CHECK(till_tile(plots, 2, 1, (TilePosition){0, 0}));
    CHECK(till_tile(plots, 2, 1, (TilePosition){1, 0}));
    Tile *first = &plots[0];
    CHECK(water_tile(first));
    CHECK(!water_tile(first));
    CHECK(plant_carrot(first));
    CHECK(first->watered && first->crop.species == CROP_CARROT && first->crop.growth_days == 0);
    CHECK(plant_carrot(&plots[1]));
    advance_field_day(plots, 2);
    CHECK(!first->watered && first->crop.growth_days == 1);
    CHECK(!plant_carrot(first));
    CHECK(first->crop.growth_days == 1);

    // A missed day delays the harvest. The dry neighbor never advances.
    advance_field_day(plots, 2);
    CHECK(first->crop.growth_days == 1);
    for (int day = 2; day <= 6; day++) {
        CHECK(!carrot_ready(first->crop));
        CHECK(water_tile(first));
        CHECK(!harvest_carrot(first));
        CHECK(first->watered && first->crop.growth_days == day - 1);
        advance_field_day(plots, 2);
        CHECK(first->crop.growth_days == day);
    }
    CHECK(carrot_ready(first->crop));
    CHECK(water_tile(first));
    CHECK(harvest_carrot(first));
    CHECK(first->crop.species == CROP_NONE && first->crop.growth_days == 0);
    CHECK(!harvest_carrot(first));
    CHECK(first->terrain == TILLED_SOIL && first->watered);
    CHECK(plant_carrot(first));
    advance_field_day(plots, 2);
    CHECK(first->crop.growth_days == 1 && !first->watered);
    CHECK(plots[1].crop.species == CROP_CARROT && plots[1].crop.growth_days == 0);
    Tile overdue = { TILLED_SOIL, false, { CROP_CARROT, 7 } };
    CHECK(harvest_carrot(&overdue));
    CHECK(overdue.terrain == TILLED_SOIL && !overdue.watered);
    return 0;
}
