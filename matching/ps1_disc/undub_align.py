#!/usr/bin/env python3
"""Pairs the Android voice lines with the files of the Japanese PS1 discs, for scripts/undub (jp_voice_map.tsv).

    undub_align.py --us <US disc 1> <US disc 2> --jp <JP disc 1> <JP disc 2> [--repo DIR] [--out TSV] [--report TSV]

The Android table CCD::fileNoToSoundCpkIdx (0x8f6e78) uses the US discs' VALKYRIE.BIN file numbers. The Japanese
discs (SLPM-86379 / 86380) have the same file table format and key, but 4590 files instead of 4473: the Japanese
release keeps ~120 voice files (enemy battle lines, spell chants in more parts) that the US release dropped, so most
files sit 66, 117 or 123 numbers later. The tables are aligned file by file (each disc pair merged; shared numbers
hold the same data):
  * the battle voice table (VALKYRIE.BIN file 1, SLZ type 2; 1242 u16 file numbers, every character's and enemy's
    battle lines in the order of the Android CNV_FNo2VoiceIndex table's first column) has the same layout on both
    releases, so its entries pair the files directly (each one checked by Whisper on samples);
  * identical files anchor the rest (difflib), and the runs between anchors are aligned by dynamic programming on
    the file kind (header bytes; voice files by their header size) and, for voice files, the ratio of the two
    ADPCM lengths (the Japanese line and the English one take a similar time), keeping the table's pairs.

Writes <out> ("soundData ID<TAB>JP file", for the Android voice-range IDs 379-3526 whose US file is a voice file
paired with a Japanese voice file, plus the alternate / PSP-file IDs of the Android battle voice table's rows) and prints the checks: the correlation of the line lengths, and how many lines
are within 1.5x of the Android clip's length."""
import argparse, difflib, hashlib, math, os, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, os.path.join(HERE, '..', '..', 'scripts', 'undub'))
sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(HERE, 'music'))
from make_undub import Disc, file_table, parse_voice  # noqa: E402
from ps1drv import slz  # noqa: E402

FILE_TO_CPK = 0x8f6e78  # CCD::fileNoToSoundCpkIdx: 2503 x {file number, soundData ID}
VOICE_IDS = range(379, 3527)
CNV_TABLE, CNV_ROWS = 0x8fe2a8, 0x4da  # CNV_FNo2VoiceIndex: 6 x s16 per row


def file_offset(so, vaddr):
    phoff, = struct.unpack_from('<Q', so, 0x20)
    phentsize, phnum = struct.unpack_from('<HH', so, 0x36)
    for i in range(phnum):
        p_type, _, p_offset, p_vaddr, _, p_filesz = struct.unpack_from('<IIQQQQ', so, phoff + i * phentsize)
        if p_type == 1 and p_vaddr <= vaddr < p_vaddr + p_filesz:
            return vaddr - p_vaddr + p_offset
    raise ValueError(hex(vaddr))


def sound_pairs(so):
    o = file_offset(so, FILE_TO_CPK)
    return [struct.unpack_from('<ii', so, o + 8 * j) for j in range(2503)]


TABLE_HEAD = struct.pack('<4H', 30050, 12337, 58, 0)  # the bytes just before the table


def battle_voice_table(path):
    """The battle voice table: u16 file numbers after the last TABLE_HEAD in file 1, up to a 0."""
    d = Disc(path)
    lba, sectors = file_table(d)[1]
    u = slz(d.sec(lba, sectors))
    s = u.rindex(TABLE_HEAD) + 8
    out = []
    while True:
        a, = struct.unpack_from('<H', u, s + 2 * len(out))
        if a == 0:
            return out
        out.append(a)


def features(paths):
    """file number -> (kind, md5, voice samples or 0, sample rate) over both discs of a release."""
    out = {}
    for p in paths:
        d = Disc(p)
        for n, (lba, sectors) in file_table(d).items():
            if n in out or sectors == 0:
                continue
            data = d.sec(lba, sectors)
            v = parse_voice(data)
            kind = 'voice%02x' % data[0] if v else data[:8].hex()
            out[n] = (kind, hashlib.md5(data).hexdigest(), len(v[1]) // 16 * 28 if v else 0, v[0] if v else 0, n)
    return out


FIXED = {}  # US file -> JP file from the battle voice table


def score(a, b):
    if a[4] in FIXED:
        return 50.0 if FIXED[a[4]] == b[4] else -50.0
    if a[1] == b[1]:
        return 10.0
    if a[2] and b[2]:
        s = max(-1.0, 2 - 1.5 * abs(math.log(a[2] / a[3] / (b[2] / b[3]))))
        return s - (1.5 if a[0] != b[0] else 0)  # another header size: the line in more or fewer parts
    return 1.0 if a[0] == b[0] else -8.0


GAP = -3.0


def align(U, J):
    ui, ji = sorted(U), sorted(J)
    inv = {b: a for a, b in FIXED.items()}
    ku = ['fixed%d' % i if i in FIXED else U[i][1] for i in ui]  # the table's pairs share a key: anchors too
    kj = ['fixed%d' % inv[j] if j in inv else J[j][1] for j in ji]
    sm = difflib.SequenceMatcher(None, ku, kj, autojunk=False)
    M = {}
    for op, a1, a2, b1, b2 in sm.get_opcodes():
        if op == 'equal':
            for t in range(a2 - a1):
                M[ui[a1 + t]] = ji[b1 + t]
            continue
        A = [U[ui[i]] for i in range(a1, a2)]
        B = [J[ji[j]] for j in range(b1, b2)]
        n, m = len(A), len(B)
        if not n or not m:
            continue
        S = [[GAP * j for j in range(m + 1)]] + [[GAP * i] + [0.0] * m for i in range(1, n + 1)]
        T = [[2] * (m + 1)] + [[1] + [0] * m for _ in range(n)]
        for i in range(1, n + 1):
            Si, Sp, Ti, Ai = S[i], S[i - 1], T[i], A[i - 1]
            for j in range(1, m + 1):
                d = Sp[j - 1] + score(Ai, B[j - 1])
                u = Sp[j] + GAP
                l = Si[j - 1] + GAP
                if d >= u and d >= l:
                    Si[j], Ti[j] = d, 0
                elif u >= l:
                    Si[j], Ti[j] = u, 1
                else:
                    Si[j], Ti[j] = l, 2
        i, j = n, m
        while i and j:
            t = T[i][j]
            if t == 0:
                M[ui[a1 + i - 1]] = ji[b1 + j - 1]
                i, j = i - 1, j - 1
            elif t == 1:
                i -= 1
            else:
                j -= 1
    bad = [(a, b, M.get(a)) for a, b in FIXED.items() if a in U and M.get(a) != b]
    if bad:
        print('table pairs not kept (out of order):', len(bad), bad[:10])
    return M


def hca_seconds(cpk_path, ids):
    sys.path.insert(0, HERE)
    from cpk import itoc
    ent = itoc(cpk_path)
    f = open(cpk_path, 'rb')
    out = {}
    for i in ids:
        if i not in ent:
            continue
        o, fs, _ = ent[i]
        f.seek(o)
        h = f.read(0x60)
        if h[:3] != b'HCA':
            continue
        rate = int.from_bytes(h[13:16], 'big')
        frames = int.from_bytes(h[16:20], 'big')
        out[i] = frames * 1024 / rate
    return out


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--us', nargs=2, required=True)
    ap.add_argument('--jp', nargs=2, required=True)
    ap.add_argument('--repo', default=os.path.abspath(os.path.join(HERE, '..', '..')))
    ap.add_argument('--out', default=os.path.join(HERE, '..', '..', 'scripts', 'undub', 'jp_voice_map.tsv'))
    ap.add_argument('--report', help='also write id, US file, JP file, US / JP / Android seconds')
    a = ap.parse_args()
    so = open(os.path.join(a.repo, 'extracted/lib/arm64-v8a/libMyGame.so'), 'rb').read()
    U, J = features(a.us), features(a.jp)
    print('US files %d, JP files %d' % (len(U), len(J)))
    tu, tj = battle_voice_table(a.us[0]), battle_voice_table(a.jp[0])
    if len(tu) != len(tj):
        sys.exit('battle voice tables differ in length: %d / %d' % (len(tu), len(tj)))
    FIXED.update(zip(tu, tj))
    print('battle voice table: %d entries, %d files' % (len(tu), len(FIXED)))
    M = align(U, J)
    pairs = {}
    for k, v in sound_pairs(so):
        if v in VOICE_IDS and v not in pairs and k in U and U[k][2]:
            pairs[v] = k
    rows, unpaired = [], []
    for v, k in sorted(pairs.items()):
        j = M.get(k)
        if j is not None and J[j][2]:
            rows.append((v, k, j))
        else:
            unpaired.append((v, k))
    # The Android battle voice table (CNV_FNo2VoiceIndex: file, soundData ID, up to 4 alternate soundData IDs) has the
    # rows of the PS1 table. Battles play the alternates (mostly the same recording again, e.g. 3441 for file 1526) and,
    # in 32 rows, PSP files: those IDs get the Japanese file of the row.
    o = file_offset(so, CNV_TABLE)
    have = {r[0] for r in rows}
    extra = 0
    for i in range(min(CNV_ROWS, len(tu))):
        row = struct.unpack_from('<6h', so, o + 12 * i)
        if row[0] != tu[i] and row[0] < 4900:
            continue  # not the same row (only PSP files, numbered above the PS1 ones, may differ)
        j = tj[i]
        for v in row[1:]:
            if v in VOICE_IDS and v not in have and j in J and J[j][2]:
                rows.append((v, tu[i], j))
                have.add(v)
                extra += 1
    rows.sort()
    print('from the Android battle voice table (alternates, PSP files): %d more IDs' % extra)
    hs = hca_seconds(os.path.join(a.repo, 'extracted/assets/soundData.cpk'), [r[0] for r in rows])
    with open(a.out, 'w') as f:
        f.write('# soundData ID\tJapanese VALKYRIE.BIN file (scripts/undub; made by matching/ps1_disc/undub_align.py)\n')
        for v, k, j in rows:
            f.write('%d\t%d\n' % (v, j))
    if a.report:
        with open(a.report, 'w') as f:
            f.write('id\tus_file\tjp_file\tus_s\tjp_s\tandroid_s\n')
            for v, k, j in rows:
                f.write('%d\t%d\t%d\t%.3f\t%.3f\t%.3f\n' % (v, k, j, U[k][2] / U[k][3], J[j][2] / J[j][3], hs.get(v, 0)))
    # checks
    xs = [(math.log(J[j][2] / J[j][3]), math.log(hs[v])) for v, k, j in rows if v in hs and hs[v] > 0]
    n = len(xs)
    mx, my = sum(x for x, _ in xs) / n, sum(y for _, y in xs) / n
    c = sum((x - mx) * (y - my) for x, y in xs) / math.sqrt(sum((x - mx) ** 2 for x, _ in xs) *
                                                           sum((y - my) ** 2 for _, y in xs))
    within = sum(abs(x - y) < math.log(1.5) for x, y in xs)
    same = sum(U[k][1] == J[j][1] for v, k, j in rows)
    print('voice IDs with a US voice file: %d; paired with a JP file: %d (identical bytes: %d); unpaired: %d %s' %
          (len(pairs), len(rows), same, len(unpaired), unpaired[:10]))
    print('JP vs Android line length: log correlation %.3f, within 1.5x: %d / %d (%.1f %%)' %
          (c, within, n, 100 * within / n))
    print('wrote', a.out)


if __name__ == '__main__':
    main()
