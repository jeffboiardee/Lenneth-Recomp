#!/usr/bin/env python3
"""Generate native_port/src/cr_image_recipe.inc: how to build the Square Enix data image from the Crunchyroll
libMyGame.so, so that players with the Crunchyroll release need nothing else.

usage: gen_cr_recipe.py SE.so CR.so segments.txt    (segments.txt comes from crmap.py)

The recipe is a zlib stream of LEB128 numbers (zigzag where signed), read by native_port/src/cr_image.cpp:
  image size, image address, .text size
  copies:   count, then (gap from the previous end, zigzag file offset delta from the previous end, length)
  literals: count, then (gap from the previous end, length, bytes)
  pointers: count, then (gap from the previous slot, zigzag value delta)
Everything the game reads is identical to the image build_data_image.py makes from SE.so, which is checked here. Machine
code is only approximate, and exception tables are left zero: the translated code uses neither.
"""
import re
import struct
import sys
import zlib
from pathlib import Path

from build_data_image import build_image
from crmap import Elf

ROOT = Path(__file__).resolve().parent.parent
OUT = ROOT / "native_port/src/cr_image_recipe.inc"
EXACT = [".rodata", ".init_array", ".fini_array", ".data.rel.ro", ".got", ".data", ".bss"]
COPIED = [".text", ".rodata", ".init_array", ".fini_array", ".data.rel.ro", ".data"]
TEXT_WINDOW = 64  # bytes kept exact at each constant the translated code reads from .text
GRAM = 8


def text_constants(text):
    found = set()
    for folder in ("lift", "src"):
        for path in (ROOT / "native_port" / folder).rglob("*"):
            if path.suffix in (".c", ".cpp", ".h", ".inc"):
                for m in re.finditer(r"LIFT_DATA_AT\((0x[0-9a-fA-F]+)", path.read_text("utf-8", "ignore")):
                    a = int(m.group(1), 16)
                    if text["addr"] <= a < text["addr"] + text["size"]:
                        found.add(a)
    return sorted(found)


def varint(out, v):
    while v > 127:
        out.append(v & 127 | 128)
        v >>= 7
    out.append(v)


def zigzag(out, v):
    varint(out, v * 2 if v >= 0 else -v * 2 - 1)


def main():
    se, cr = Elf(sys.argv[1]), Elf(sys.argv[2])
    lo, hi, ref, _, _, reloc_offsets = build_image(se.e, se.secs)
    text = se.sec[".text"]

    pointers = {a - lo: t for a, t in se.slots.items() if lo <= a and a + 8 <= hi and t is not None}
    copies = []
    for line in open(sys.argv[3]):
        a, c, n = (int(v, 16) for v in line.split())
        name = se.secof(a)
        if name in COPIED and cr.secof(c) == name:
            s = cr.sec[name]
            copies.append((a - lo, s["offset"] + c - s["addr"], n))

    def apply(copies, literals):
        img = bytearray(hi - lo)
        for a, f, n in copies:
            img[a:a + n] = cr.e[f:f + n]
        for a, b in literals:
            img[a:a + len(b)] = b
        for a, t in pointers.items():
            img[a:a + 8] = struct.pack("<Q", t)
        return img

    ranges = [(se.sec[n]["addr"] - lo, se.sec[n]["addr"] - lo + se.sec[n]["size"]) for n in EXACT]
    text_end = text["addr"] + text["size"] - lo
    for a in text_constants(text):
        ranges.append((a - lo, min(a - lo + TEXT_WINDOW, text_end)))

    grams = {}
    for name in (".rodata", ".data.rel.ro", ".data"):
        s = cr.sec[name]
        for f in range(s["offset"], s["offset"] + s["size"] - GRAM):
            grams.setdefault(cr.e[f:f + GRAM], []).append(f)

    img = apply(copies, [])
    literals, extra = {}, []
    for start, end in ranges:
        i = start
        while i < end:
            if img[i] == ref[i]:
                i += 1
                continue
            best = (0, 0)
            for f in grams.get(ref[i:i + GRAM], [])[:200]:
                n = GRAM
                while i + n < end and f + n < len(cr.e) and cr.e[f + n] == ref[i + n]:
                    n += 1
                best = max(best, (n, f))
            n, f = best
            if n and i + n <= end:
                extra.append((i, f, n))
                img[i:i + n] = ref[i:i + n]
                i += n
            else:
                literals[i] = ref[i]
                img[i] = ref[i]
                i += 1

    # Later copies replace earlier ones: cut the first set around the second so that the list is sorted and disjoint.
    extra = sorted(set(extra))
    final = list(extra)
    for a, f, n in copies:
        pos = a
        for b, _, m in extra:
            if b + m <= pos or b >= a + n:
                continue
            if b > pos:
                final.append((pos, f + pos - a, b - pos))
            pos = b + m
        if pos < a + n:
            final.append((pos, f + pos - a, a + n - pos))
    final.sort()
    runs = []
    for i in sorted(literals):
        if runs and runs[-1][0] + len(runs[-1][1]) == i:
            runs[-1][1].append(literals[i])
        else:
            runs.append((i, bytearray([literals[i]])))

    img = apply(final, runs)
    for start, end in ranges:
        if img[start:end] != ref[start:end]:
            sys.exit(f"the recipe does not reproduce {start + lo:x}..{end + lo:x}")

    out = bytearray()
    for v in (hi - lo, lo, text["size"]):
        varint(out, v)
    varint(out, len(final))
    at = src = 0
    for a, f, n in final:
        varint(out, a - at)
        zigzag(out, f - src)
        varint(out, n)
        at, src = a + n, f + n
    varint(out, len(runs))
    at = 0
    for a, b in runs:
        varint(out, a - at)
        varint(out, len(b))
        out += b
        at = a + len(b)
    varint(out, len(pointers))
    at = value = 0
    for a, t in sorted(pointers.items()):
        varint(out, a - at)
        zigzag(out, t - value)
        at, value = a, t

    relocs = b"".join(struct.pack("<I", a) for a in sorted(reloc_offsets))
    packed = zlib.compress(bytes(out), 9)
    lines = [
        "// Generated by matching/gen_cr_recipe.py; do not edit.",
        f"constexpr std::size_t kRecipeSize = {len(out)};",
        f"constexpr std::uint32_t kImageCrc = {zlib.crc32(img)}u;",
        f"constexpr std::uint32_t kRelocsCrc = {zlib.crc32(relocs)}u;",
        "constexpr unsigned char kRecipe[] = {",
    ]
    lines += [",".join(map(str, packed[i:i + 32])) + "," for i in range(0, len(packed), 32)]
    lines.append("};")
    OUT.write_text("\n".join(lines) + "\n", "ascii", newline="\n")
    print(f"copies {len(final)}, literal bytes {len(literals)} in {len(runs)} runs, pointers {len(pointers)}, "
          f"relocs {len(reloc_offsets)}, recipe {len(out)} bytes, {len(packed)} compressed")
    if len(sys.argv) > 4:
        Path(sys.argv[4]).write_bytes(img)


if __name__ == "__main__":
    main()
