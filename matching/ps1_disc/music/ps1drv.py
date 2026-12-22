# The game's sound driver, booted from the player's own disc image: boot executable (driver code) plus VALKYRIE.BIN
# (resident tone table and sample bank, SE programs). Addresses are from SLUS-01156 / SLUS-01179 (same driver bytes).
# See ../README.md, "System sound effects from the sound driver" and "Music".
import os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
from psxiso import Disc
from vptoc import decrypt, entries
from mips import CPU

CTX = 0x800964b4          # the driver context the game uses
DRV_INIT = 0x80014a6c     # init(ctx)
DRV_SE_PROGRAMS = 0x80014620
DRV_TICK = 0x80015398     # tick(ctx), run at 4233600 / u16[ctx+0x58] Hz
DRV_SEND_WAVE = 0x80019060  # send_wave(ctx, wave, 0, 0): tone table into a bank slot, samples to SPU RAM
DRV_START_MUSIC = 0x8001a5f8  # start_music(ctx, sequence)
SPU_SET_ADDR = 0x8001d940  # libspu SpuSetTransferStartAddr(addr)
SPU_WRITE = 0x8001d8e0     # libspu SpuWrite(data, size) (DMA)
MALLOC = 0x80013104
FREE = 0x8001336c
CRIT_ENTER = 0x80024b70    # Enter/ExitCriticalSection wrappers
CRIT_EXIT = 0x80024b60


def slz(h):
    """tri-Ace SLZ, types 1 and 2 (16-byte header "SLZ", type, u32 packed, u32 unpacked, u32 next)."""
    assert h[:3] == b'SLZ', h[:4]
    kind = h[3]
    ds = struct.unpack('<I', h[8:12])[0]
    s = 16; out = bytearray(); fl = 0; cnt = 0
    while len(out) < ds:
        if cnt == 0:
            fl = h[s]; s += 1; cnt = 8
        cnt -= 1; bit = fl & 1; fl >>= 1
        if bit:
            out.append(h[s]); s += 1; continue
        b0, b1 = h[s], h[s + 1]; s += 2
        dd = b0 | (b1 & 15) << 8; ln = (b1 >> 4) + 3
        if kind == 2 and (b1 >> 4) == 15:
            if dd < 0x100:
                cnt_fill = dd + 0x13; v = h[s]; s += 1
            else:
                cnt_fill = (dd >> 8) + 3; v = dd & 0xff
            out += bytes([v]) * cnt_fill
            continue
        if dd == 0:
            break
        for _ in range(ln):
            out.append(out[-dd])
    return bytes(out[:ds])


class Game:
    """One disc image: its boot executable, VALKYRIE.BIN and the file table."""

    def __init__(self, path):
        self.disc = Disc(path)
        fs = {n: (l, z) for n, l, z in self.disc.files()}
        exe = [n for n in fs if n.startswith('SLUS_')][0]
        l, z = fs[exe]
        self.exe = self.disc.sec(l, (z + 2047) // 2048)[:z]
        self.vb_lba = fs['VALKYRIE.BIN'][0]
        w, b = decrypt(self.disc.sec(150, 0x6400 // 2048 + 1))
        self.toc = entries(w, b)

    def file(self, n):
        e = self.toc[n] if 0 <= n < len(self.toc) else None
        if e is None:
            return None
        lba, sectors = e
        return self.disc.sec(lba, sectors)

    def boot(self):
        """A CPU with the driver initialised and the resident bank (bank slot 6, SPU 0x1010) loaded."""
        pc0, gp, taddr, tsize = struct.unpack('<4I', self.exe[0x10:0x20])
        ram = bytearray(0x200000)
        ram[taddr & 0x1fffff:(taddr & 0x1fffff) + tsize] = self.exe[0x800:0x800 + tsize]
        blob = self.disc.sec(self.vb_lba, 0x39000 // 2048 + 8)
        bank = blob[0x24550:0x39000]
        prog = slz(blob[0x39000:])
        c = CPU(ram, bytes(0x80000)); c.tick = 0
        heap = [0x80180000]

        def malloc(cc):
            n = (cc.r[4] + 15) & ~15; p = heap[0]; heap[0] += n; return p
        c.hooks[MALLOC] = malloc
        c.hooks[FREE] = lambda cc: 0
        c.call(DRV_INIT, (CTX,), limit=50000000)
        c.spuram[0x1010:0x1010 + len(bank)] = bank
        pb = 0x801f6ff0
        c.ram[pb & 0x1fffff:(pb & 0x1fffff) + len(prog)] = prog
        c.call(DRV_SE_PROGRAMS, (CTX, pb))
        n = (struct.unpack('<H', blob[0x24004:0x24006])[0] - 12) // 28
        t = (CTX + 0x1d40) & 0x1fffff
        for i in range(n):
            e = bytearray(blob[0x2400c + 28 * i:0x2400c + 28 * i + 28])
            st, lp = struct.unpack('<II', e[12:20])
            e[12:20] = struct.pack('<II', st + 0x1010, lp + 0x1010)
            c.ram[t + 28 * i:t + 28 * i + 28] = e
        c.ram[t + 28 * n:t + 28 * n + 4] = b'\xff\xff\xff\xff'
        return c
