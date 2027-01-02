# Reject a click one pixel outside a scrolled grid

A click at screen x = 64 with a camera offset of −65 lands at world x = −1. In C17, dividing −1 by 32 gives 0. If you divide first, an outside click can select the first column.

Translate into world pixels, then check each axis against its half-open extent before dividing. For five columns of width 48, accept x from 0 through 239. Reject 240. Write the output only after both axes pass.

**Test the distinction.** Keep the cursor fixed and move the camera across the edge. Seed the output with a known position and require a miss to leave it untouched. Include a rectangular grid so exchanging width and height can fail.

**Reuse.** In a scrolling spreadsheet, account for the header before applying the scroll offset. This example assumes uniform positive cell sizes, integer pixels and sums and products that fit in an int. Variable-width cells need a different lookup.

**Proof.** [screen_to_tile](../src/world/grid.c) and [boundary cases](../tests/grid_picking.c), revision `e308d66`. Agent ran this on 2026-12-30. Success is silent with exit status 0.

```sh
out=$(mktemp -d) &&
cc -std=c17 -Isrc tests/grid_picking.c src/world/grid.c -o "$out/grid" &&
"$out/grid"
```
