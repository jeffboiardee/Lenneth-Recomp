# Runs one song through the game's sound driver and records what the driver writes to the SPU, tick by tick.
#
# A music file (VALKYRIE.BIN 2212-2291) is: u32 offset of the wave block, an SLZ type 1 sequence at +4, and the wave
# block (the same layout as the resident bank: u32 total, s16 header size, tone table at +0xc, then SPU ADPCM). The
# game's loader (field overlay, PS1 0x80059800) sends the wave block with send_wave, unpacks the sequence and calls
# start_music; this does the same with the SPU transfer hooked.
#
# Loop: the sequencer state (24 track records of 0x58 bytes at ctx+0x9c) is compared tick by tick. The first exact
# repeat at least a second apart gives a loop (start, period); some songs repeat exactly only every second or third
# time round, so periods P/2, P/3, P/4 over which every track's read pointer (+4) repeats are tried too, and so are
# starts moved back while the read pointers repeat. These are candidates: the renderer checks which one loops
# seamlessly. With the Android version's loop length as a hint, a period within 3 ticks of it over which every
# read pointer repeats for a whole period is taken as soon as it shows (some songs never repeat their whole state:
# a voice runs on freely across the loop; the renderer then crossfades the seam). A song whose state stops changing
# for 5 s, or cycles with no track reading on, has ended (no loop).
#
# Output (.evt, little-endian): "VPEV", u32 version 1, u32 ticks, u32 loop_start, u32 loop_period (0 = no loop),
# u32 end_tick (last tick with sequencer activity), then ticks x u16 timer target (tick length = target / 4233600 s),
# the SPU RAM after the upload (512 KiB), u32 event count and events {u32 tick, u16 register offset, u16 value}.
import struct, sys
from ps1drv import (Game, CTX, DRV_TICK, DRV_SEND_WAVE, DRV_START_MUSIC, SPU_SET_ADDR, SPU_WRITE, CRIT_ENTER,
                    CRIT_EXIT, slz)

TRACKS = (CTX + 0x9c) & 0x1fffff
TRACK_SIZE = 0x58
SEQ = 0x80140000
WAVE = 0x80100000
TAIL_S = 5.0       # seconds after the loop start before the file's loop region begins (release / reverb tails)
MAX_TICKS = 120000  # ~19 min at 104 Hz


def hinted_loop(ptrs, cum, hint_s, tol=0.01):
    """(start, period) of a loop whose length in seconds is within `tol` of hint_s and over which most tracks'
    read pointers repeat for a whole period (some songs have tracks that cycle on their own, shorter loops), or None.
    ptrs[t-1] / cum[t] are the read pointers after tick t and the time at its end (cum[0] = 0)."""
    t = len(ptrs)
    if not hint_s or cum[t] < 2 * hint_s * (1 + tol):
        return None
    cols = [[p[i] for p in ptrs] for i in range(24)]
    best = None
    lo = hint_s * (1 - tol)
    hi = hint_s * (1 + tol)
    j = t - 1
    while j > 0 and cum[t] - cum[j] < lo:
        j -= 1
    while j > 0 and cum[t] - cum[j] <= hi:
        per = t - j
        if 2 * per > t:
            break
        win = slice(t - per, t)
        prev = slice(t - 2 * per, t - per)
        active = [i for i in range(24) if len(set(cols[i][t - per:t])) > 1]
        ok = [i for i in active if cols[i][win] == cols[i][prev]]
        score = (len(ok), -abs(cum[t] - cum[j] - hint_s))
        if active and 2 * len(ok) >= len(active) and (best is None or score > best[0]):
            best = (score, per, ok)
        j -= 1
    if best is None:
        return None
    _, per, ok = best
    start = t - 2 * per + 1
    while start > 1 and all(cols[i][start - 2] == cols[i][start - 2 + per] for i in ok):
        start -= 1
    return start, per


def majority_loop(ptrs):
    """(start, period) of the loop most tracks share when their parts cycle at different lengths (so the whole state
    repeats only after their LCM), from each track's own period over the second half of the capture; or None."""
    t = len(ptrs)
    h = t // 2
    pers = {}
    active = 0
    for i in range(24):
        col = [p[i] for p in ptrs]
        if len(set(col[h:])) <= 1:
            continue
        active += 1
        tail = col[h:]
        for per in range(2, t // 4):
            if col[h - per:t - per] == tail:
                pers[i] = per
                break
    if not pers:
        return None
    best = None
    for per in sorted(set(pers.values())):
        ok = [i for i, q in pers.items() if per % q == 0]
        if best is None or len(ok) > len(best[1]):
            best = (per, ok)
    per, ok = best
    if 2 * len(ok) < active:
        return None
    cols = {i: [p[i] for p in ptrs] for i in ok}
    start = t - 2 * per + 1
    while start > 1 and all(c[start - 2] == c[start - 2 + per] for c in cols.values()):
        start -= 1
    return start, per


def capture(game, n, extra_ticks=None, hint_s=None, log=print):
    """hint_s: the loop length of the Android version of the song in seconds (checked against the PS1 data)."""
    data = game.file(n)
    if data is None:
        raise ValueError('file %d is not on this disc' % n)
    woff = struct.unpack_from('<I', data)[0]
    if not (16 <= woff < len(data)) or data[4:7] != b'SLZ':
        raise ValueError('file %d is not a music file' % n)
    c = game.boot()
    c.ram[WAVE & 0x1fffff:(WAVE & 0x1fffff) + len(data)] = data
    seq = slz(data[4:])
    c.ram[SEQ & 0x1fffff:(SEQ & 0x1fffff) + len(seq)] = seq
    addr = [0]

    def set_addr(cc):
        addr[0] = cc.r[4]; return 0

    def write(cc):
        src = cc.r[4] & 0x1fffff; size = cc.r[5]; a = addr[0]
        cc.spuram[a:a + size] = cc.ram[src:src + size]
        return size
    c.hooks[SPU_SET_ADDR] = set_addr
    c.hooks[SPU_WRITE] = write
    c.hooks[CRIT_ENTER] = lambda cc: 0
    c.hooks[CRIT_EXIT] = lambda cc: 0
    c.call(DRV_SEND_WAVE, (CTX, WAVE + woff, 0, 0), limit=50000000)
    spuram = bytes(c.spuram)
    c.call(DRV_START_MUSIC, (CTX, SEQ), limit=50000000)

    targets = []
    ptrs = []
    cum = [0.0]
    seen = {}
    hinted = None  # (start, period) near the Android loop length over which most tracks repeat
    hinted_tick = 0
    loop0 = period0 = None  # first exact repeat of the sequencer state: loop0 + period0 has the state of loop0
    end_tick = None
    last_change = 0
    prev = None
    t = 0
    stop_at = MAX_TICKS
    while t < stop_at:
        t += 1
        c.tick = t
        c.call(DRV_TICK, (CTX,), limit=50000000)
        targets.append(c.rd(CTX + 0x58, 2))
        cum.append(cum[-1] + targets[-1] / 4233600)
        blk = bytes(c.ram[TRACKS:TRACKS + 24 * TRACK_SIZE])
        ptrs.append(tuple(struct.unpack_from('<I', blk, TRACK_SIZE * i + 4)[0] for i in range(24)))
        if blk != prev:
            last_change = t
        prev = blk
        if loop0 is not None or end_tick is not None:
            continue
        hz = 4233600 / max(1, targets[-1])
        if t - last_change > 5 * hz:  # nothing has changed for 5 s: the song has ended
            end_tick = last_change
            stop_at = t + int(8 * hz)
            continue
        if hint_s and hinted is None and t % 1024 == 0 and cum[t] >= 2 * hint_s * 1.01:
            hinted = hinted_loop(ptrs, cum, hint_s)
            if hinted is not None:
                # Keep looking a while for an exact repeat of the whole state, which loops without a seam.
                hinted_tick = t
                stop_at = min(MAX_TICKS, t + int(max(120.0, 1.5 * hint_s) * hz))
        if hinted is None and t % 8192 == 0 and t >= 16384:
            # No exact repeat yet: do most tracks loop on their own (the Android loop length may differ)?
            hinted = majority_loop(ptrs)
            if hinted is not None:
                hinted_tick = t
                stop_at = min(MAX_TICKS, t + int(120.0 * hz))
        first = seen.get(blk)
        if first is not None and t - first >= hz:
            if all(ptrs[j] == ptrs[first - 1] for j in range(first - 1, t)):
                # The state cycles without any track reading on (an effect or a vibrato after the last note).
                last_ptr = max(j + 1 for j in range(t) if j == 0 or ptrs[j] != ptrs[j - 1])
                end_tick = last_ptr
                stop_at = t + int(8 * hz)
            else:
                loop0, period0 = first, t - first
                stop_at = t + int((TAIL_S + 1.5) * hz) + (extra_ticks or 0)
                if hint_s and hinted is None:  # run on far enough to check the Android loop length too
                    stop_at = max(stop_at, loop0 + int(2 * hint_s * 1.01 * hz) + 8 + int((TAIL_S + 1.5) * hz))
        elif first is None:
            seen[blk] = t
    if loop0 is not None and hinted is None and hint_s:
        hinted = hinted_loop(ptrs, cum, hint_s)
    if loop0 is None and end_tick is None and hinted is not None:
        loop0, period0 = hinted
        t_needed = hinted_tick + int((TAIL_S + 1.5) * 4233600 / max(1, targets[-1])) + (extra_ticks or 0)
        if t < t_needed:  # cannot happen with the 120 s search above, but keep the tail rendering honest
            raise RuntimeError('file %d: capture too short after the hinted loop' % n)
    if loop0 is None and end_tick is None:
        raise RuntimeError('file %d: no loop or end within %d ticks' % (n, MAX_TICKS))

    def backoff(start, per):
        while start > 1 and ptrs[start - 2] == ptrs[start - 2 + per]:
            start -= 1
        return start

    # Loop candidates, shortest first; make_music keeps the first whose two ends sound the same, else the last (the
    # loop near the Android length, crossfaded, when only most tracks repeat).
    candidates = []
    if loop0 is not None:
        for k in (4, 3, 2):
            if period0 % k == 0:
                pk = period0 // k
                if all(ptrs[j - 1] == ptrs[j - 1 + pk] for j in range(loop0, loop0 + pk)):
                    candidates += [(backoff(loop0, pk), pk), (loop0, pk)]
                    break
        candidates += [(backoff(loop0, period0), period0), (loop0, period0)]
        seen_c = set()
        candidates = [x for x in candidates if not (x in seen_c or seen_c.add(x))]
        if hinted is not None:  # the fallback when none loops seamlessly: last
            candidates = [x for x in candidates if x != hinted] + [hinted]
    events = [(tk, o, v) for tk, o, v in c.log]
    ls, per = candidates[-1] if candidates else (0, 0)
    return dict(ticks=t, targets=targets, spuram=spuram, events=events, loop_start=ls, period=per,
                end_tick=end_tick or 0, candidates=candidates)


def write_evt(path, cap):
    with open(path, 'wb') as f:
        f.write(b'VPEV' + struct.pack('<5I', 1, cap['ticks'], cap['loop_start'], cap['period'], cap['end_tick']))
        f.write(struct.pack('<%dH' % len(cap['targets']), *cap['targets']))
        f.write(cap['spuram'])
        f.write(struct.pack('<I', len(cap['events'])))
        f.write(b''.join(struct.pack('<IHH', tk, o, v & 0xffff) for tk, o, v in cap['events']))


if __name__ == '__main__':
    disc, n, out = sys.argv[1], int(sys.argv[2]), sys.argv[3]
    cap = capture(Game(disc), n)
    write_evt(out, cap)
    rate = 4233600 / cap['targets'][-1]
    print('file %d: %d ticks (%.1f Hz), loop candidates %s, end %d, %d SPU writes' % (
        n, cap['ticks'], rate, cap['candidates'], cap['end_tick'], len(cap['events'])))
