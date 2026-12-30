#pragma once

// The fast-forward sign (two triangles pointing right) in the top right corner of the current GL surface, which is
// width x height pixels. It stays there: high enough to sit above the Skip button. Drawn over the finished frame; the GL state the game set is put back.
void valkyrie_draw_fast_forward_icon(int width, int height);

// Whether the point (surface pixels, origin top left) is on the sign or just around it: a click there changes the speed.
bool valkyrie_fast_forward_icon_hit(int width, int height, float x, float y);
