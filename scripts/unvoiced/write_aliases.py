#!/usr/bin/env python3
"""Writes custom-voices/aliases.tsv from docs/unvoiced/all_lines.tsv.

Identical lines that appear in several scene variants are listed once in the docs, with the other places under
"also_at". The game shows each place under its own line id; aliases.tsv maps every "also at" id to the listed one,
so one generated file (uv-<listed id>.<ext>) serves all of them (lift/unvoiced_voice_port.cpp, audio/custom_sfx.h).

Usage: python3 -I scripts/unvoiced/write_aliases.py [--lines docs/unvoiced/all_lines.tsv] [--out custom-voices]
"""
import argparse
import csv
import os


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--lines', default='docs/unvoiced/all_lines.tsv')
    ap.add_argument('--out', default='custom-voices')
    a = ap.parse_args()
    os.makedirs(a.out, exist_ok=True)
    n = 0
    with open(a.lines, newline='', encoding='utf-8') as f, \
            open(os.path.join(a.out, 'aliases.tsv'), 'w', encoding='utf-8') as out:
        out.write('# line id\tline id whose uv- file it plays (written by scripts/unvoiced/write_aliases.py)\n')
        for row in csv.DictReader(f, delimiter='\t'):
            if row.get('voicing') != 'unvoiced':
                continue
            for alias in (row.get('also_at') or '').split():
                out.write(f"{alias}\t{row['id']}\n")
                n += 1
    print(f'{n} aliases written to {os.path.join(a.out, "aliases.tsv")}')


if __name__ == '__main__':
    main()
