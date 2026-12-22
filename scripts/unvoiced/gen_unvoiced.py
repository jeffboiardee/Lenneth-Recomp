#!/usr/bin/env python3
"""Lists the game's dialogue lines (voiced and unvoiced) from the Android data, for custom voice work.

Where the text lives (worked out from libMyGame.so):
  * extracted/assets/discData.cpk holds the game's files under their PS1 VALKYRIE.BIN numbers ("file numbers").
  * A field / event scene file is a link table: {i32 count, i32 header_size, count x {u32 type, i32 size}}, then
    the blocks back to back (Field::InitFieldData -> Field::SetDataSub). Block type 24 is the scene's English text,
    a COMPHEADER ("SLZ") block that Field::SetDataSub decodes with CDecompress::allocAndDecodeN into
    Field::pUtf8MessageHead. Field::CFieldMessage::MessageStartInit hands it to MessageAccess::setTable, and the
    script shows message N with MessageAccess::setCurrentByMsgId(N).
  * Decoded, it is a MessageTable: magic 0xFFEECCBB, u32 data offset (from +4), then (u32 msg id, u32 offset)
    pairs; each message is UTF-8 with control codes (\\x0b + two letters + parameters, \\x0c + one byte).
  * \\x0bvo marks a line the game voices (the voice id comes from the event script); \\x0bvr + u16 names an
    explicit voice id. A scene line without either is unvoiced.
  * A few other files hold message tables inside other containers (battle tutorial, god camp / Valhalla text,
    world map descriptions); they are found by decoding every SLZ block in discData.cpk.

The decoding is done by decomp_tool (build.sh), which runs the game's own CDecompress code as translated in
native_port/lift/generated/.

Usage:
  scripts/unvoiced/build.sh /tmp/decomp_tool
  python3 -I scripts/unvoiced/gen_unvoiced.py --data-root <repo with extracted/> --tool /tmp/decomp_tool \\
      [--out <repo>/docs/unvoiced]
The output is game script text: keep it out of git (docs/unvoiced/ is in .gitignore).
"""
import argparse
import concurrent.futures as cf
import os
import re
import struct
import subprocess
import sys
import tempfile
from collections import defaultdict

MAGIC = b'\xbb\xcc\xee\xff'
SCENE_FIRST_ID = 0x0e  # ids 0x0..0xd of a scene table are the same system messages in every field file


def load_cpk_module(data_root):
    here = os.path.dirname(os.path.abspath(__file__))
    for d in (os.path.join(here, '..', '..', 'matching', 'ps1_disc'), os.path.join(data_root, 'matching', 'ps1_disc')):
        if os.path.exists(os.path.join(d, 'cpk.py')):
            sys.path.insert(0, os.path.abspath(d))
            import cpk  # noqa: E402
            return cpk
    sys.exit('cpk.py (matching/ps1_disc) not found')


def message_table(d):
    """Returns [(msg_id, bytes)] for a decoded MessageTable."""
    base = 4 if d[:4] == MAGIC else 0
    dofs = struct.unpack_from('<I', d, base)[0]
    n = (dofs - 4) // 8
    data = base + dofs
    out = []
    for i in range(n):
        mid, off = struct.unpack_from('<II', d, base + 4 + 8 * i)
        start = data + off
        if start >= len(d):
            continue
        out.append((mid, d[start:message_end(d, start)]))
    return out


def message_end(d, i):
    """The message's end: its NUL terminator, skipping control-code parameters (which may hold 0 bytes, such as
    `\\x0bsp\\x00` or the portrait index of `\\x0bcd\\x00\\x00Name\\n`). The runtime reader in
    native_port/lift/unvoiced_voice_port.cpp (message_bytes) follows the same rules."""
    n = len(d)
    while i < n and d[i] != 0:
        if d[i] == 0x0b:
            code = d[i + 1:i + 3]
            i += 3
            if code in (b'cd', b'vr'):
                i += 2
            elif code in ONE_BYTE:
                i += 1
            elif code == b'co' and i < n and d[i] < 0x20:
                i += 1
        elif d[i] == 0x0c:
            i += 2
        else:
            i += 1
    return min(i, n)


ONE_BYTE = {b'sp', b'wt', b'wi', b'rg', b'cr'}


def parse(s):
    """Splits a message into (speaker, clean text, voiced, explicit voice ids)."""
    speaker = ''
    voiced = False
    voice_ids = []
    out = bytearray()
    i = 0
    n = len(s)
    while i < n:
        c = s[i]
        if c == 0x0b and i + 2 < n + 1:
            code = s[i + 1:i + 3]
            i += 3
            if code == b'vo':
                voiced = True
            elif code == b'vr':
                voiced = True
                if i + 2 <= n:
                    voice_ids.append(struct.unpack_from('<H', s, i)[0])
                i += 2
            elif code in ONE_BYTE:
                i += 1
            elif code == b'co':
                if i < n and s[i] < 0x20:
                    i += 1
            elif code == b'cd':
                if s[i:i + 2] == b'\xff\xff':
                    e = s.find(b'\n', i + 2)
                    e = n if e < 0 else e
                    speaker = s[i + 2:e].decode('utf-8', 'replace').strip()
                    i = e + 1
                else:
                    # a portrait index (2 bytes), then usually "Name\n"
                    i += 2
                    e = s.find(b'\n', i)
                    name = s[i:e] if 0 <= e - i <= 40 else b''
                    if name and b'\x0b' not in name and b'\xe3\x80\x8c' not in name:
                        speaker = name.decode('utf-8', 'replace').strip()
                        i = e + 1
            # ct (centre) and unknown codes take no parameter
            continue
        if c == 0x0c:
            i += 2
            continue
        out.append(c)
        i += 1
    text = out.decode('utf-8', 'replace')
    text = text.replace('\u300c', '').replace('\u300d', '')  # 「 」 quote marks
    text = text.replace('\u30fb', '.').replace('\uff1f', '?').replace('\uff01', '!').replace('\uff0c', ',')
    text = text.replace('\uff1a', ':').replace('\uff05', '%')
    text = '\n'.join(line.strip() for line in text.split('\n')).strip()
    return speaker, text, voiced, voice_ids


def run_tool(tool, so, jobs, workers):
    """jobs: [(key, path, offset)] -> {key: bytes or None}."""
    def chunk_run(chunk):
        r = subprocess.run([tool, so], input=''.join(f'{p} {o}\n' for _, p, o in chunk).encode(),
                           capture_output=True, check=False)
        out, pos, res = r.stdout, 0, {}
        for key, _, _ in chunk:
            if pos + 4 > len(out):
                res[key] = None
                continue
            size = struct.unpack_from('<I', out, pos)[0]
            pos += 4
            if size == 0xffffffff:
                res[key] = None
                continue
            res[key] = out[pos:pos + size]
            pos += size
        return res
    result = {}
    chunks = [jobs[k::workers] for k in range(workers) if jobs[k::workers]]
    with cf.ThreadPoolExecutor(workers) as ex:
        for res in ex.map(chunk_run, chunks):
            result.update(res)
    return result


def link_table(b):
    if len(b) < 16 or b[:8] == b'CRILAYLA':
        return None
    count, hsize = struct.unpack_from('<ii', b)
    if not (1 <= count <= 64 and hsize >= 8 + 8 * count and hsize < 4096):
        return None
    pos, blocks = hsize, []
    for k in range(count):
        t, size = struct.unpack_from('<Ii', b, 8 + 8 * k)
        if t > 24 or size < 0:
            return None
        blocks.append((t, pos, size))
        pos += size
    if pos > len(b) + 16:
        return None
    return blocks


OTHER_KINDS = {
    1988: 'Battle tutorial',
    4807: 'God camp / Valhalla (Odin, Freya, chapter events)',
    4797: 'World map descriptions',
}


def md_escape(t):
    return t.replace('|', '\\|').replace('\n', '<br>')


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--data-root', required=True, help='repo checkout holding extracted/ (Android data)')
    ap.add_argument('--tool', required=True, help='decomp_tool built by build.sh')
    ap.add_argument('--out', help='output folder (default <data-root>/docs/unvoiced)')
    ap.add_argument('--workers', type=int, default=os.cpu_count() or 4)
    args = ap.parse_args()
    root = os.path.abspath(args.data_root)
    out_dir = os.path.abspath(args.out or os.path.join(root, 'docs', 'unvoiced'))
    cpk = load_cpk_module(root)
    disc = os.path.join(root, 'extracted', 'assets', 'discData.cpk')
    so = os.path.join(root, 'extracted', 'lib', 'arm64-v8a', 'libMyGame.so')
    entries = cpk.itoc(disc)

    tmp = tempfile.mkdtemp(prefix='unvoiced_')
    jobs = []  # (key, path, offset)
    with open(disc, 'rb') as f:
        for num, (off, fsize, _) in sorted(entries.items()):
            f.seek(off)
            b = f.read(fsize)
            blocks = link_table(b)
            if blocks and any(t == 24 for t, _, _ in blocks):
                path = os.path.join(tmp, f'{num}.bin')
                with open(path, 'wb') as w:
                    w.write(b)
                for t, pos, _ in blocks:
                    if t == 24:
                        jobs.append((('field', num, pos), path, pos))
            elif num in OTHER_KINDS and b'SLZ' in b:
                path = os.path.join(tmp, f'{num}.bin')
                with open(path, 'wb') as w:
                    w.write(b)
                o = b.find(b'SLZ')
                while o >= 0:
                    jobs.append((('other', num, o), path, o))
                    o = b.find(b'SLZ', o + 1)
    decoded = run_tool(args.tool, so, jobs, max(1, args.workers))

    # rows: one per (source file, msg id)
    rows = []
    for (kind, num, _), d in sorted(decoded.items(), key=lambda kv: kv[0][1:]):
        if not d or d[:4] != MAGIC:
            continue
        table = message_table(d)
        tdict = dict(table)
        if kind == 'field' and (tdict.get(1) == b'Skill' or max(tdict) >= 0x200):
            continue  # camp / menu string tables (files 2175-2185: item names, descriptions), not scene text
        for mid, raw in table:
            if kind == 'field' and mid < SCENE_FIRST_ID:
                continue
            speaker, text, voiced, vids = parse(raw)
            if not re.search(r'[A-Za-z0-9]|\.\.\.', text):
                continue
            rows.append(dict(kind=kind, file=num, msg=mid, speaker=speaker, text=text, voiced=voiced, vids=vids))

    # Group identical lines (same speaker, text and voicing) across the room variants that repeat them.
    groups = {}
    order = []
    for r in rows:
        key = (r['kind'] if r['kind'] == 'other' else 'field', r['speaker'], r['text'], r['voiced'])
        if key not in groups:
            groups[key] = dict(r, ids=[])
            order.append(key)
        groups[key]['ids'].append(f"{r['file']}-{r['msg']:04x}")

    os.makedirs(out_dir, exist_ok=True)
    lines = [groups[k] for k in order]
    for g in lines:
        g['id'] = g['ids'][0]
        g['voice_file'] = '' if g['voiced'] else f"uv-{g['id']}"

    def tsv_row(g):
        return '\t'.join([g['id'], 'voiced' if g['voiced'] else 'unvoiced', g['kind'],
                          OTHER_KINDS.get(g['file'], f"field file {g['file']}"), g['speaker'],
                          g['text'].replace('\n', ' / '), ','.join(str(v) for v in g['vids']),
                          g['voice_file'], ' '.join(g['ids'][1:])])
    header = 'id\tvoicing\tsource\tarea\tspeaker\ttext\tvoice_ids\tcustom_voice_name\talso_at'
    with open(os.path.join(out_dir, 'all_lines.tsv'), 'w', encoding='utf-8') as w:
        w.write(header + '\n' + ''.join(tsv_row(g) + '\n' for g in lines))
    unv = [g for g in lines if not g['voiced']]
    with open(os.path.join(out_dir, 'unvoiced.tsv'), 'w', encoding='utf-8') as w:
        w.write(header + '\n' + ''.join(tsv_row(g) + '\n' for g in unv))

    # Markdown: field lines in blocks of 100 file numbers, the other sources in one file.
    by_block = defaultdict(list)
    for g in unv:
        by_block['other' if g['kind'] == 'other' else f"field_{g['file'] // 100 * 100:04d}"].append(g)
    per_area = defaultdict(lambda: [0, 0])
    for g in lines:
        area = OTHER_KINDS.get(g['file']) if g['kind'] == 'other' else f"field files {g['file'] // 100 * 100}-{g['file'] // 100 * 100 + 99}"
        per_area[area][0 if g['voiced'] else 1] += 1
    md_files = []
    for block in sorted(by_block):
        name = f'{block}.md'
        md_files.append((block, name, len(by_block[block])))
        with open(os.path.join(out_dir, name), 'w', encoding='utf-8') as w:
            title = 'Other sources' if block == 'other' else f"Field files {block[6:]}-{int(block[6:]) + 99}"
            w.write(f'# Unvoiced lines: {title}\n\nSee README.md for the id scheme.\n')
            cur = None
            for g in by_block[block]:
                area = OTHER_KINDS.get(g['file'], f"Field file {g['file']}")
                if area != cur:
                    cur = area
                    w.write(f'\n## {area}\n\n| id | speaker | text | also at |\n|---|---|---|---|\n')
                w.write(f"| {g['id']} | {md_escape(g['speaker'])} | {md_escape(g['text'])} | {' '.join(g['ids'][1:])} |\n")

    nv = sum(1 for g in lines if g['voiced'])
    with open(os.path.join(out_dir, 'README.md'), 'w', encoding='utf-8') as w:
        w.write('# Dialogue lines and their ids (unvoiced lines for custom voices)\n\n')
        w.write('Generated by `scripts/unvoiced/gen_unvoiced.py` from the Android game data (discData.cpk). '
                'Game script text: not for redistribution; this folder is git-ignored.\n\n')
        w.write(f'- Distinct lines: {len(lines)} ({nv} voiced, {len(unv)} unvoiced). Identical lines repeated in several '
                'room variants are listed once, with the other places under "also at".\n')
        w.write('- `unvoiced.tsv`: every unvoiced line; `all_lines.tsv`: voiced and unvoiced (voiced lines carry the '
                'explicit voice ids the text names, `\\x0bvr`; most voiced lines take their voice from the event script).\n'
                '- Voiced / unvoiced comes from the line\'s own markers (`\\x0bvo`, `\\x0bvr`); it is not cross-checked '
                'against the event scripts, so a line the script voices without a marker would be listed as unvoiced.\n\n')
        w.write('## Id scheme\n\n'
                '`<file>-<msg>`: `file` is the scene file\'s number in discData.cpk (the same number as the PS1 '
                'VALKYRIE.BIN index, which `CCD::OpenReadMalloc` loads), `msg` the message id in hex, the value the '
                'event script passes to `MessageAccess::setCurrentByMsgId` when it shows the line. Both are known at '
                'run time when the line is shown, so the pair identifies it uniquely.\n\n'
                'Custom voice file name: `custom-voices/uv-<file>-<msg>.{wav,flac,ogg,mp3}` (e.g. `uv-3611-0017.wav`). '
                'With `audio.generated_voices` on in vp-settings.ini, the game plays that file when the line opens '
                '(field and event messages, Valhalla, world map; `native_port/lift/unvoiced_voice_port.cpp`); '
                '`VALKYRIE_TRACE_UVOICE=1` logs each line id as it opens. Lines repeated in several scenes are listed '
                'once: `scripts/unvoiced/write_aliases.py` writes `custom-voices/aliases.tsv` so the other places play '
                'the listed line\'s file. The `custom_voice_name` column is the file name.\n\n'
                'Sources other than field scenes use the file number of the container and the message id the same way '
                '(battle tutorial 1988, god camp / Valhalla 4807, world map 4797).\n\n')
        w.write('## Counts by area\n\n| area | voiced | unvoiced |\n|---|---|---|\n')
        for area in sorted(per_area, key=lambda a: (a.startswith('field') is False, a)):
            v, u = per_area[area]
            w.write(f'| {area} | {v} | {u} |\n')
        w.write('\n## Files\n\n')
        for block, name, n in md_files:
            w.write(f'- [{name}]({name}): {n} unvoiced lines\n')
    print(f'{len(lines)} distinct lines: {nv} voiced, {len(unv)} unvoiced -> {out_dir}')
    for p in os.listdir(tmp):
        os.remove(os.path.join(tmp, p))
    os.rmdir(tmp)


if __name__ == '__main__':
    main()
