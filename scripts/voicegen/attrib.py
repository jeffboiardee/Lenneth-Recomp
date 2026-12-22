#!/usr/bin/env python3
"""Step 3: who speaks each line. Reads docs/unvoiced/all_lines.tsv (scripts/unvoiced) and writes, to the work
folder:
  lines.tsv   every unvoiced line: id, category, speaker, gender, text (cleaned for speech)
  voiced.tsv  every voiced line with a speaker: id, speaker, text, voice_ids (to find reference clips)
Categories: char (a named speaker), char_ctx (no name line, reads as speech: the speaker of the message
before it in the same file, a guess), narration (no speaker, attributed to the field file's main einherjar),
narration_none (no speaker, left out), ui (labels, item finds, menus, map / report texts: left out),
silent (nothing to say, e.g. "..."), fragment (battle tutorial lines: left out).
The speaker is the message's name line (\\x0bcd) or, failing that, its first line when that line is a name. In the
battle tutorial (file 1988) the text comes as one-line messages after a message holding only the speaker's name.
"""
import argparse, csv, collections, os, re

HERE = os.path.dirname(os.path.abspath(__file__))
EINHERJAR = {'Arngrim', 'Jelanda', 'Belenus', 'Lawfer', 'Llewelyn', 'Kashell', 'Janus', 'Jun', 'Nanami', 'Yumei',
             'Mystina', 'Lorenta', 'Lucian', 'Jayle', 'Grey', 'Aelia', 'Badrach', 'Shiho', 'Suo', 'Gandar',
             'Lyseria', 'Celia', 'Freya', 'Valkyrie', 'Platina', 'Lezard', 'Brahms', 'Barbarossa', 'Genevieve'}
FEMALE = {'Valkyrie', 'Platina', 'Freya', 'Jelanda', 'Nanami', 'Yumei', 'Mystina', 'Lorenta', 'Aelia', 'Shiho',
          'Lyseria', 'Celia', 'Genevieve', 'Claire', 'Millia', 'Asaka', 'Ai', 'Maria', 'Geena', 'Minayo',
          'Malabeth', 'Sprite', 'Elf', 'Hel', 'Silmeria', 'Hrist', 'Iseria Queen', 'Lady', 'Princess', 'Queen',
          'Woman', 'Mother', 'Wife', 'Girl', 'Old woman', 'Old Woman', 'Female Mage', 'Maid', 'Foster Mother',
          'Nun', 'Sister', 'Daughter', 'Grandmother', 'Waitress', 'Female', 'Lady-in-waiting', 'Sorceress'}
FEMALE_WORDS = ('woman', 'mother', 'wife', 'girl', 'female', 'queen', 'princess', 'lady', 'maid', 'sister', 'nun',
                'daughter', 'grandma', 'witch', 'priestess', 'waitress', 'sorceress')
CHILD_WORDS = ('child', 'boy', 'girl', 'kid')


def clean_name(s):
    s = re.sub(r'^.*[\x00-\x1f]', '', s)           # leading control bytes (face / position codes)
    s = re.sub(r'^[^A-Za-z]+', '', s)
    return s.strip(' .:')


NAME_NOUNS = {'man', 'woman', 'priest', 'girl', 'boy', 'voice', 'soldier', 'knight', 'mage', 'vampire'}


def is_name(s):
    """A speaker name: up to three words, each capitalized ("Fuyuki's Father") except a few nouns after a capitalized
    word ("Old man", "Woman's voice"). Narration first lines ("It is insane") and labels fail."""
    if not s or len(s) > 24 or not re.fullmatch(r"[A-Z][A-Za-z'-]*( [A-Za-z][A-Za-z'-]*){0,2}", s):
        return False
    words = s.split()
    if words[0] in {'It', 'Her', 'His', 'Each', 'There', "There's", 'The', 'And', 'Like', 'You', 'Which', 'This',
                    'That', 'What', 'When', 'Where', 'Who', 'But', 'So', 'If', 'In', 'On', 'At', 'Yes', 'No'}:
        return False
    return all(w[0].isupper() or w in NAME_NOUNS for w in words[1:])


def clean_text(t):
    t = re.sub(r'[\x00-\x1f\x7f]', ' ', t)
    t = t.replace('{@', '').replace('$', ' ').replace('\ufffd', ' ')
    t = re.sub(r'(?<=[.!?])ct(?=[A-Z])', ' ', t)
    t = t.replace(' / ', ' ').replace('“', '"').replace('”', '"')
    return re.sub(r'\s+', ' ', t).strip()


def gender(name):
    n = name.lower()
    if name in FEMALE or any(w in n for w in FEMALE_WORDS):
        return 'f'
    if any(w in n for w in CHILD_WORDS):
        return 'c'
    return 'm'


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--repo', default=os.path.abspath(os.path.join(HERE, '..', '..')))
    ap.add_argument('--work', required=True)
    a = ap.parse_args()
    rows = [r for r in csv.DictReader(open(os.path.join(a.repo, 'docs/unvoiced/all_lines.tsv')), delimiter='\t',
                                      quoting=csv.QUOTE_NONE) if re.fullmatch(r'\d+-[0-9a-f]+', r['id'] or '')]
    out = []
    tut_speaker = ''
    for r in rows:
        raw = r['text'] or ''
        segs = raw.split(' / ')
        spk = clean_name(r['speaker'] or '')
        if spk and not is_name(spk):
            spk = ''
        body = segs
        first = clean_name(segs[0])
        if not spk and len(segs) > 1 and is_name(first):
            spk, body = first, segs[1:]
        elif spk and len(segs) > 1 and clean_name(segs[0]) == spk:
            body = segs[1:]
        text = clean_text(' / '.join(body))
        fid = r['id'].split('-')[0]
        if fid == '1988':
            # Battle tutorial: one screen line per message (headings and sentence fragments) after a message
            # holding only the speaker's name. Attributed, but left out (category fragment): a voice per
            # fragment would play as choppy snippets.
            if len(segs) == 1 and is_name(first) and first in EINHERJAR | {'Valkyrie'}:
                tut_speaker = first
                out.append(dict(r=r, cat='ui', spk='', text=text))
                continue
            out.append(dict(r=r, cat='fragment', spk=spk or tut_speaker, text=text))
            continue
        if r['voicing'] == 'voiced':
            out.append(dict(r=r, cat='voiced', spk=spk, text=text))
            continue
        letters = re.sub(r'[^A-Za-z]', '', text)
        if re.search(r'[\u3040-\u30ff\u4e00-\u9fff]|\.\d\d[_ -]', raw):   # debug menus (Japanese scene lists)
            out.append(dict(r=r, cat='ui', spk='', text=text))
            continue
        if spk:
            cat = 'char' if len(letters) >= 2 else 'silent'
        elif not letters:
            cat = 'silent'
        elif fid in ('4797',) or re.match(r'(You (found|obtained|got|received)|Obtained|Received|Got )', text) \
                or (len(text) < 40 and not re.search(r'[.!?…]$', text)) or re.search(r'[\u3040-\u30ff\u4e00-\u9fff]', text):
            cat = 'ui'
        else:
            cat = 'narration_none'
        out.append(dict(r=r, cat=cat, spk=spk, text=text))
    # A field message with no name line that reads as speech (first / second person, a question or an exclamation)
    # usually continues the window before it: take the speaker of the nearest earlier message of the same file
    # (category char_ctx, a guess; generation can leave these out).
    speech = re.compile(r"\b(I|I'm|I've|I'll|me|my|mine|we|us|our|you|your|you're)\b|[?!]", re.I)
    last = {}
    for o in sorted(out, key=lambda o: (o['r']['id'].split('-')[0], int(o['r']['id'].split('-')[1], 16))):
        f = o['r']['id'].split('-')[0]
        if o['spk']:
            last[f] = o['spk']
        elif o['cat'] == 'narration_none' and o['r']['source'] == 'field' and f != '3735' and f in last \
                and speech.search(o['text']):
            o['cat'], o['spk'] = 'char_ctx', last[f]
    # Narration in a field file whose dialogue is mostly one einherjar (their recruitment story): theirs.
    by_file = collections.defaultdict(collections.Counter)
    for o in out:
        f = o['r']['id'].split('-')[0]
        if o['spk'] and o['spk'] not in ('Valkyrie', 'Freya', 'Platina'):
            by_file[f][o['spk']] += 1
    for o in out:
        if o['cat'] != 'narration_none':
            continue
        f = o['r']['id'].split('-')[0]
        if o['r']['source'] != 'field' or not by_file[f]:
            continue
        top, n = by_file[f].most_common(1)[0]
        if top in EINHERJAR and n >= 0.5 * sum(by_file[f].values()):
            o['cat'], o['spk'] = 'narration', top
    with open(os.path.join(a.work, 'lines.tsv'), 'w') as w:
        w.write('id\tcategory\tspeaker\tgender\ttext\n')
        for o in out:
            if o['cat'] == 'voiced':
                continue
            g = gender(o['spk']) if o['spk'] else ''
            w.write(f"{o['r']['id']}\t{o['cat']}\t{o['spk']}\t{g}\t{o['text']}\n")
    with open(os.path.join(a.work, 'voiced.tsv'), 'w') as w:
        w.write('id\tspeaker\ttext\tvoice_ids\n')
        for o in out:
            if o['cat'] == 'voiced':
                w.write(f"{o['r']['id']}\t{o['spk']}\t{o['text']}\t{o['r']['voice_ids']}\n")
    c = collections.Counter(o['cat'] for o in out)
    print(dict(c))
    sp = collections.Counter(o['spk'] for o in out if o['cat'] in ('char', 'char_ctx', 'narration'))
    print(len(sp), 'speakers;', sp.most_common(30))


if __name__ == '__main__':
    main()
