"""Flags sprites drawn without their texture in captured frames.

Capture frames with VALKYRIE_DUMP_EVERY=<n> VALKYRIE_DUMP_DIR=<dir> (src/game_main.cpp), then run
  python3 flatbox.py <dir>
It reports small axis-aligned rectangles of one exact colour whose four sides all border other colours:
textured game art almost never produces those, an untextured or blank-texture sprite does. Expect a few
false positives from flat pixel blocks inside large close-up sprites."""
# Flags small axis-aligned rectangles of one exact colour in captured frames: a sprite drawn without its texture.
import sys, os, glob
from multiprocessing import Pool
def scan(path):
    d = open(path, 'rb').read(); parts = d.split(b'\n', 3); W, H = map(int, parts[1].split()); px = parts[3]
    def c(x, y): o = (y * W + x) * 3; return px[o:o + 3]
    hits = []
    seen = set()
    for y in range(0, H - 6, 3):
        for x in range(0, W - 4, 3):
            col = c(x, y)
            if sum(col) < 60 or (x, y) in seen: continue
            # grow a uniform run right and down
            w = 0
            while x + w < W and c(x + w, y) == col: w += 1
            if w < 4 or w > 80: continue
            h = 0
            while y + h < H and all(c(x + i, y + h) == col for i in range(w)): h += 1
            if h < 6 or h > 80 or w * h < 40: continue
            # the run can start inside the shape: back up to its left and top edges
            while x > 0 and all(c(x - 1, y + j) == col for j in range(h)): x -= 1; w += 1
            while y > 0 and all(c(x + i, y - 1) == col for i in range(w)): y -= 1; h += 1
            def frac(cells): cells = list(cells); return sum(1 for q in cells if q == col) / max(1, len(cells))
            sides = [frac(c(x + i, y - 1) for i in range(w)) if y > 0 else 0,
                     frac(c(x + i, y + h) for i in range(w)) if y + h < H else 0,
                     frac(c(x - 1, y + j) for j in range(h)) if x > 0 else 0,
                     frac(c(x + w, y + j) for j in range(h)) if x + w < W else 0]
            if max(sides) > 0.2: continue  # an irregular flat patch (clouds, sky), not a rectangle
            for yy in range(y, y + h, 3):
                for xx in range(x, x + w, 3): seen.add((xx, yy))
            hits.append((x, y, w, h, tuple(col)))
    return path, hits
if __name__ == '__main__':
    files = sorted(glob.glob(sys.argv[1] + '/frame_*.ppm'))
    with Pool(10) as p:
        for path, hits in p.imap(scan, files):
            if hits: print(os.path.basename(path), hits[:4])
