#pragma once

// The fast-forward sign (two triangles pointing right) in the top right corner of the current GL surface, which is
// width x height pixels, or left of right_edge (pixels from the left) when something else has that corner (0: none). Drawn over the finished frame; the GL state the game set is put back.
void valkyrie_draw_fast_forward_icon(int width, int height, int right_edge);
