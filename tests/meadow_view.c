#include "meadow_view.h"
#include <stdio.h>

int main(void)
{
    // At -0.5 px the first tile starts at screen x = 1. Pixel 0 is empty.
    const MeadowView outside = meadow_view(-0.5f, 0, true, 0, 0);
    if (outside.camera_x != -1 || outside.has_selection) {
        fprintf(stderr, "Expected camera x=-1 and no selection at screen x=0; got x=%d, selected=%d\n",
                outside.camera_x, outside.has_selection);
        return 1;
    }

    const MeadowView inside = meadow_view(-0.5f, 0, true, 1, 0);
    if (!inside.has_selection || inside.selected.column != 0 || inside.selected.row != 0) {
        fprintf(stderr, "Expected tile (0, 0) at screen x=1\n");
        return 1;
    }

    const MeadowView edge = meadow_view(31.5f, -0.5f, true, 0, 1);
    if (edge.camera_x != 32 || edge.camera_y != -1 || !edge.has_selection ||
        edge.selected.column != 1 || edge.selected.row != 0) {
        fprintf(stderr, "Expected camera (32, -1) and tile (1, 0) at screen (0, 1)\n");
        return 1;
    }
    return 0;
}
