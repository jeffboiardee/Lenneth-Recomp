#!/usr/bin/env python3
"""Build a flat data image from libMyGame.so for the lifted engine's PTR_/DAT_ symbols.

The image covers vaddrs [.text start, end of .bss) and keeps the original vaddrs as offsets:
image_offset = vaddr - IMAGE_LO. Ghidra labels some constants inside .text as DAT_, so the image must
include that range too. PROGBITS bytes are copied from the file, NOBITS stays zero, and every
R_AARCH64_RELATIVE relocation inside the range has its addend written as the stored pointer value.

Ghidra addresses used in symbol names are vaddr + GHIDRA_BASE_OFFSET (0x100000).
The output is generated from a user-supplied .so and is not meant to be committed.
"""

import argparse
import struct
import sys
from pathlib import Path

GHIDRA_BASE_OFFSET = 0x100000
SHT_RELA = 4
SHT_NOBITS = 8
SHT_DYNSYM = 11
R_AARCH64_ABS64 = 0x101
R_AARCH64_JUMP_SLOT = 0x402
R_AARCH64_GLOB_DAT = 0x401
R_AARCH64_RELATIVE = 0x403
IMAGE_SECTION = ".text"


def read_sections(elf: bytes):
    if elf[:4] != b"\x7fELF" or elf[4] != 2 or elf[5] != 1:
        raise ValueError("expected a little-endian ELF64 file")
    shoff = struct.unpack_from("<Q", elf, 0x28)[0]
    shentsize, shnum, shstrndx = struct.unpack_from("<HHH", elf, 0x3A)
    raw = []
    for i in range(shnum):
        raw.append(struct.unpack_from("<IIQQQQIIQQ", elf, shoff + i * shentsize))
    names_off = raw[shstrndx][4]
    sections = []
    for (name, typ, flags, addr, offset, size, link, *_rest) in raw:
        end = elf.index(b"\0", names_off + name)
        sections.append({
            "name": elf[names_off + name:end].decode(),
            "type": typ,
            "addr": addr,
            "offset": offset,
            "size": size,
            "link": link,
        })
    return sections


def read_dynsyms(elf: bytes, sections):
    """Return (value, defined) for each .dynsym entry, indexed by symbol number."""
    dynsym = next(s for s in sections if s["type"] == SHT_DYNSYM)
    symbols = []
    for pos in range(dynsym["offset"], dynsym["offset"] + dynsym["size"], 24):
        _st_name, _st_info, _st_other, st_shndx, st_value, _st_size = struct.unpack_from("<IBBHQQ", elf, pos)
        symbols.append((st_value, st_shndx != 0))
    return symbols


def build_image(elf: bytes, sections):
    lo = next(s["addr"] for s in sections if s["name"] == IMAGE_SECTION)
    alloc_end = [s["addr"] + s["size"] for s in sections if s["addr"] >= lo and s["addr"] != 0]
    hi = max(alloc_end)
    image = bytearray(hi - lo)

    for s in sections:
        if s["addr"] < lo or s["addr"] == 0 or s["type"] == SHT_NOBITS or s["size"] == 0:
            continue
        chunk = elf[s["offset"]:s["offset"] + s["size"]]
        image[s["addr"] - lo:s["addr"] - lo + len(chunk)] = chunk

    symbols = read_dynsyms(elf, sections)
    text = next(s for s in sections if s["name"] == IMAGE_SECTION)
    text_end = text["addr"] + text["size"]
    relocs = 0
    unresolved = 0
    data_pointer_offsets = []
    for s in sections:
        if s["type"] != SHT_RELA:
            continue
        for pos in range(s["offset"], s["offset"] + s["size"], 24):
            r_offset, r_info, r_addend = struct.unpack_from("<QQq", elf, pos)
            rtype = r_info & 0xFFFFFFFF
            if not (lo <= r_offset and r_offset + 8 <= hi):
                continue
            if rtype == R_AARCH64_RELATIVE:
                value = r_addend
            elif rtype in (R_AARCH64_GLOB_DAT, R_AARCH64_JUMP_SLOT, R_AARCH64_ABS64):
                sym_value, defined = symbols[r_info >> 32]
                if not defined:
                    unresolved += 1
                    continue
                value = sym_value + r_addend
            else:
                continue
            value &= 0xFFFFFFFFFFFFFFFF
            struct.pack_into("<Q", image, r_offset - lo, value)
            relocs += 1
            if lo <= value < hi and not (text["addr"] <= value < text_end):
                data_pointer_offsets.append(r_offset - lo)
    return lo, hi, bytes(image), relocs, unresolved, data_pointer_offsets


def main(argv):
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    parser.add_argument("so", type=Path, help="path to libMyGame.so (arm64-v8a)")
    parser.add_argument("out", type=Path, help="output .bin path")
    args = parser.parse_args(argv)

    elf = args.so.read_bytes()
    sections = read_sections(elf)
    lo, hi, image, relocs, unresolved, data_pointer_offsets = build_image(elf, sections)
    args.out.parent.mkdir(parents=True, exist_ok=True)
    args.out.write_bytes(image)
    relocs_path = args.out.with_name(args.out.name + ".relocs")
    relocs_path.write_bytes(b"".join(struct.pack("<I", off) for off in data_pointer_offsets))
    print(f"image vaddr [0x{lo:x}, 0x{hi:x}) size=0x{len(image):x} resolved_pointers={relocs} imports_left_zero={unresolved}")
    print(f"data_pointer_slots={len(data_pointer_offsets)} written to {relocs_path.name}")
    print(f"ghidra range [0x{lo + GHIDRA_BASE_OFFSET:x}, 0x{hi + GHIDRA_BASE_OFFSET:x})")
    return 0


if __name__ == "__main__":
    sys.exit(main(sys.argv[1:]))
