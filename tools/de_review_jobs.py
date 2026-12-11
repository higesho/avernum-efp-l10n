"""Make bilingual review jobs for German (skill review.md). Output: work/review_de/jobs/rNN.md"""
import json, glob, os, re, sys, collections
TR = 'trans'; OUT = 'work/review_de/jobs'; os.makedirs(OUT, exist_ok=True)
PER = int(sys.argv[1]) if len(sys.argv) > 1 else 420
voices = json.load(open(f'{TR}/voices_de.json', encoding='utf-8'))
gl = json.load(open(f'{TR}/glossary_de.json', encoding='utf-8'))
gl = gl if isinstance(gl, list) else gl.get('terms', gl)
terms = [(t['en'], t['de'], t.get('g', '')) for t in gl if t.get('en') and t.get('de') and len(t['en']) > 2]
files = sorted(glob.glob(f'{TR}/chunks/*.json'), key=lambda f: os.path.basename(f))
DU = re.compile(r'\b(du|dich|dir|dein\w*)\b')
POLITE = re.compile(r'(?<![.!?„‚(]\s)(?<!^)(?<!„)\b(Ihr|Euch|Euer\w*|Eure\w*)\b')
SIE = re.compile(r'(?<![.!?„‚]\s)(?<!^)(?<!„)\b(Sie|Ihnen)\b')
UML = re.compile(r'\b(fur|uber|Schlussel|konnen|mussen|zuruck|naturlich|Strasse|heisst|grosse?n?)\b')
APOS = re.compile(r"\b[A-ZÄÖÜ]\w+['’]s\b")
def party_form(sp):
    v = voices.get(sp, '')
    m = re.search(r'[Pp]arty\s*(?:→|->)\s*[^:]*:\s*(du|Ihr|ihr)', v)
    return m.group(1) if m else None
seen = {}; units = []
for f in files:
    name = os.path.basename(f)[:-5]
    ch = json.load(open(f, encoding='utf-8'))
    d = json.load(open(f'{TR}/de/{name}.json', encoding='utf-8'))
    lv = d.get('_voices', {}) if isinstance(d.get('_voices'), dict) else {}
    for u in ch['units']:
        k = str(u['id']); de = d.get(k)
        if de is None or u['en'].strip() == de.strip(): continue
        key = (u['en'], de)
        if key in seen: seen[key]['dups'] += 1; continue
        sp = u.get('ctx', '')
        notes = []
        en = u['en']; kind = u['kind']
        is_help = name.startswith(('textdocs', 'textskills', 'textspell', 'texttraits', 'textstatus'))
        outside = re.sub(r'„[^“]*“', '', de)
        if not is_help and kind in ('lib', 'text', 'print_str', 'message_dialog') and DU.search(outside):
            notes.append('narration uses du (style: narration = ihr, help text = du)')
        pf = party_form(sp) if kind == 'question' else None
        if pf == 'du' and POLITE.search(de): notes.append('party→%s is du per sheet, line has Ihr/Euch' % sp)
        if pf in ('Ihr',) and DU.search(de): notes.append('party→%s is Ihr per sheet, line has du' % sp)
        if re.search(r'(?<![.!?“]\s)(?<!^)(?<!„)\bIhnen\b', de): notes.append('possible Sie-form (never used)')
        if UML.search(de): notes.append('missing umlaut?')
        if APOS.search(de): notes.append("apostrophe genitive")
        if kind == 'question' and re.search(r'\b(ich|mich|mir|mein\w*)\b', de) and not re.search(r'\b(I|me|my)\b', en) is None and '„' in de:
            notes.append('party speaks as ich (house rule: wir/uns)')
        rec = {'key': f'{name}#{k}', 'kind': kind, 'sp': sp, 'en': en, 'de': de, 'notes': notes, 'dups': 0, 'file': name, 'lv': lv}
        seen[key] = rec; units.append(rec)
jobs = [units[i:i + PER] for i in range(0, len(units), PER)]
# avoid splitting a file across jobs when cheap: fine as is
for n, job in enumerate(jobs):
    sps = collections.OrderedDict()
    for r in job:
        if r['sp'] in voices: sps[r['sp']] = voices[r['sp']]
        for a, b in r['lv'].items():
            if a not in sps: sps[a] = b
    txt = ' '.join(r['en'] for r in job)
    jt = [t for t in terms if re.search(r'\b' + re.escape(t[0]) + r'\b', txt)]
    L = [f'# Review job r{n:02d} ({len(job)} units)\n', '## Character sheet (speaker: how they talk / how the party addresses them)\n']
    L += [f'- **{a}**: {b}' for a, b in sps.items()]
    L += ['\n## Glossary (EN = DE, gender)\n'] + [f'- {a} = {b} {g}' for a, b, g in jt[:400]]
    L += ['\n## Units\n']
    cur = None
    for r in job:
        if r['file'] != cur:
            cur = r['file']; L.append(f'\n### {cur}\n')
        L.append(f"@{r['key']} [{r['kind']}] {{{r['sp']}}}" + (f" (x{r['dups']+1})" if r['dups'] else ''))
        L.append('EN: ' + r['en']); L.append('DE: ' + r['de'])
        for no in r['notes']: L.append('Note: ' + no)
        L.append('')
    open(f'{OUT}/r{n:02d}.md', 'w', encoding='utf-8').write('\n'.join(L))
print(len(units), 'units ->', len(jobs), 'jobs;', sum(len(r['notes']) > 0 for r in units), 'with notes')
c = collections.Counter(no for r in units for no in r['notes']); print(c.most_common(12))
