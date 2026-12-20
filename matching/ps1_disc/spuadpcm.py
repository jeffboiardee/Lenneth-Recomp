"""PS1 SPU ADPCM: 16-byte blocks (shift/filter byte, flag byte, 14 bytes = 28 nibbles).
Flags: bit 0 end of the stream, bit 1 repeat (with bit 0: jump to the loop start), bit 2 loop start."""
import struct

FILTERS = [(0, 0), (60, 0), (115, -52), (98, -55), (122, -60)]


def find_stream(data, hdr_end=0):
    """Offset of the ADPCM data: the first 16-byte all-zero block at or after hdr_end (the usual lead-in)."""
    for o in range(hdr_end - hdr_end % 16 if hdr_end % 16 == 0 else hdr_end, len(data) - 16, 4):
        if data[o:o + 16] == b'\0' * 16:
            return o
    return None


def decode(data, start, total=None, follow_loop=True):
    """Decodes from `start` like the SPU: plays blocks in order; at an end block with the repeat flag, jumps to the
    last loop-start block (keeps looping while `total` samples are not reached); at an end block without it, stops.
    Returns (samples, loop_start_sample or None)."""
    out = []
    s1 = s2 = 0
    o = start
    loop_addr = start
    loop_sample = None
    while o + 16 <= len(data):
        sf, fl = data[o], data[o + 1]
        if fl & 4:
            loop_addr = o
            if loop_sample is None:
                loop_sample = len(out)
        shift = sf & 0x0f
        flt = (sf >> 4) & 0x0f
        if flt > 4:
            flt = 0
        f0, f1 = FILTERS[flt]
        for i in range(28):
            nib = (data[o + 2 + i // 2] >> ((i & 1) * 4)) & 0xf
            v = (nib << 12) & 0xffff
            if v & 0x8000:
                v -= 0x10000
            v >>= shift if shift <= 12 else 9
            v += (s1 * f0 + s2 * f1 + 32) >> 6
            v = max(-32768, min(32767, v))
            out.append(v)
            s2, s1 = s1, v
        if total is not None and len(out) >= total:
            return out[:total], loop_sample
        if fl & 1:
            if fl & 2 and follow_loop and total is not None:
                o = loop_addr
                continue
            break
        o += 16
    if total is not None and len(out) < total:
        out += [0] * (total - len(out))
    return out, loop_sample
