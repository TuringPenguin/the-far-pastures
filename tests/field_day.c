#include "world/terrain.h"
#include <limits.h>
#include <stdio.h>

int main(void)
{
    const Tile initial[] = {
        { TILLED_SOIL, true,  { CROP_CARROT, 2 } },
        { TILLED_SOIL, false, { CROP_CARROT, 2 } },
        { TILLED_SOIL, true,  { CROP_NONE, 0 } },
        { .terrain = GRASS },
        { .terrain = WATER },
        { TILLED_SOIL, true,  { CROP_CARROT, INT_MAX } },
        { TILLED_SOIL, true,  { CROP_CARROT, 0 } }
    };
    enum { COUNT = sizeof initial / sizeof initial[0] };
    const int expected_days[][COUNT] = {
        { 3, 2, 0, 0, 0, INT_MAX, 1 },
        { 3, 2, 0, 0, 0, INT_MAX, 1 },
        { 3, 3, 0, 0, 0, INT_MAX, 1 }
    };
    Tile field[COUNT];
    for (size_t i = 0; i < COUNT; i++) {
        field[i] = initial[i];
    }

    // Skip watering on day two, then water only the previously dry carrot.
    for (size_t day = 0; day < sizeof expected_days / sizeof expected_days[0]; day++) {
        if (day == 2) {
            field[1].watered = true;
        }
        advance_field_day(field, COUNT);
        for (size_t i = 0; i < COUNT; i++) {
            if (field[i].terrain != initial[i].terrain ||
                field[i].crop.species != initial[i].crop.species ||
                field[i].watered || field[i].crop.growth_days != expected_days[day][i]) {
                fprintf(stderr, "Day %zu, slot %zu: expected unchanged terrain and species, "
                        "dry soil and %d growth days, got terrain=%d species=%d watered=%d days=%d\n",
                        day + 1, i, expected_days[day][i], field[i].terrain, field[i].crop.species,
                        field[i].watered, field[i].crop.growth_days);
                return 1;
            }
        }
    }
    return 0;
}
