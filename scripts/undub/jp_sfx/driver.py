"""Renders PS1 system sound effects from a Valkyrie Profile disc image alone (no save state, nothing kept from the
disc): the boot executable's own sound driver runs in a small MIPS interpreter (mips.py) on the resident tone table,
sample bank and effect programs of VALKYRIE.BIN, and its SPU register writes are played by an SPU model (spu.py, with
the reverb of reverb.py). US VALKYRIE.BIN: tone table 0x24000, bank 0x24550, programs 0x39000; Japanese: 0x23800,
0x23d50, 0x38000 (the driver code is the same). Effect n is the Android soundData ID 172 + n.

make_undub.py uses it for the effects that are Lenneth's own voice and differ between the releases: 201-204
(se-373 to se-376: her grunts and cries in the field and in battle)."""
import struct
import numpy as np
from .mips import CPU
from .spu import render
from .reverb import reverb

CTX = 0x800964b4
VOL = 0x7e40      # what the game's SE wrapper passes at full SE volume
MAXT = 1400       # ticks before treating an effect as a loop
TEMPO = 0x3a      # the driver's tick rate in the field (94 Hz); effect timing scales to it


def slz1(h):
    cs, ds = struct.unpack('<II', h[4:12]); s = 16; out = bytearray(); fl = 0; cnt = 0
    while len(out) < ds:
        if cnt == 0: fl = h[s]; s += 1; cnt = 8
        cnt -= 1; bit = fl & 1; fl >>= 1
        if bit: out.append(h[s]); s += 1; continue
        b0, b1 = h[s], h[s + 1]; s += 2; dd = b0 | (b1 & 15) << 8
        if dd == 0: break
        for _ in range((b1 >> 4) + 3): out.append(out[-dd])
    return bytes(out[:ds])


class Renderer:
    def __init__(self, disc):
        """disc: an object with sec(lba, n) and root_files() -> {name: (lba, size)} (make_undub.Disc)."""
        fs = disc.root_files()
        exe_name = [n for n in fs if n.startswith(('SLUS_', 'SLPM_', 'SLES_', 'SCPS_'))][0]
        jp = exe_name.startswith('SLPM_')
        l, z = fs[exe_name]; exe = disc.sec(l, (z + 2047) // 2048)[:z]
        pc0, gp, taddr, tsize = struct.unpack('<4I', exe[0x10:0x20])
        ram = bytearray(0x200000); ram[taddr & 0x1fffff:(taddr & 0x1fffff) + tsize] = exe[0x800:0x800 + tsize]
        tt, pr = (0x23800, 0x38000) if jp else (0x24000, 0x39000)
        blob = disc.sec(fs['VALKYRIE.BIN'][0], pr // 2048 + 8)
        bank = blob[tt + 0x550:pr]; prog = slz1(blob[pr:])
        c = CPU(ram, bytes(0x80000)); c.tick = 0
        heap = [0x80180000]
        def malloc(cc):
            n = (cc.r[4] + 15) & ~15; p = heap[0]; heap[0] += n; return p
        c.hooks[0x80013104] = malloc; c.hooks[0x8001336c] = lambda cc: 0
        c.call(0x80014a6c, (CTX,), limit=50000000)
        c.spuram[0x1010:0x1010 + len(bank)] = bank
        pb = 0x801f6ff0; c.ram[pb & 0x1fffff:(pb & 0x1fffff) + len(prog)] = prog
        c.call(0x80014620, (CTX, pb))
        n = (struct.unpack('<H', blob[tt + 4:tt + 6])[0] - 12) // 28; t = (CTX + 0x1d40) & 0x1fffff
        for i in range(n):
            e = bytearray(blob[tt + 0xc + 28 * i:tt + 0xc + 28 * i + 28]); st, lp = struct.unpack('<II', e[12:20])
            e[12:20] = struct.pack('<II', st + 0x1010, lp + 0x1010); c.ram[t + 28 * i:t + 28 * i + 28] = e
        c.ram[t + 28 * n:t + 28 * n + 4] = b'\xff\xff\xff\xff'
        c.ram[(CTX + 0x53) & 0x1fffff] = TEMPO; c.call(0x80015294, (CTX,))
        self.ram = bytes(c.ram); self.spu = bytes(c.spuram); self.regs = list(c.spu)
        self.rv = struct.unpack('<32H', c.ram[0x2bdb8:0x2bdb8 + 64])

    def render(self, se):
        """Stereo float samples at 44.1 kHz (int16 scale), trimmed to the sound, or None when it plays nothing."""
        c = CPU(self.ram, self.spu); c.spu = list(self.regs); c.tick = 0; c.log = []
        slot = c.call(0x80019b70, (CTX, se, 0, VOL))
        if not slot: return None
        sa = CTX + 0x112c + 0x34 * (slot - 1)
        for tk in range(1, MAXT):
            c.tick = tk; c.call(0x80015398, (CTX,))
            if c.rd(sa, 4) == 0: break
        rate = 4233600 / c.rd(CTX + 0x58, 2)
        dry, wet = render(c.log, self.spu, 44100 / rate, 0xffffff, tail=44100 * 2)
        out = dry.copy()
        if np.abs(wet).max() > 0:
            y = reverb(wet, self.rv, 0xf204, 0x6400, 0x6400); m = min(len(y), len(out)); out[:m] += y[:m]
        nz = np.nonzero(np.abs(out).max(1) >= 1)[0]
        if not len(nz): return None
        return out[nz[0]:nz[-1] + 1]
