"""Make bilingual review jobs for French (skill review.md). Output: work/review_fr/jobs/rNN.md"""
import json, glob, os, re, sys, collections
TR = 'trans'; OUT = 'work/review_fr/jobs'; os.makedirs(OUT, exist_ok=True)
PER = int(sys.argv[1]) if len(sys.argv) > 1 else 420
voices = json.load(open(f'{TR}/voices_fr.json', encoding='utf-8'))
gl = json.load(open(f'{TR}/glossary_fr.json', encoding='utf-8'))
gl = gl if isinstance(gl, list) else gl.get('terms', gl)
terms = [(t['en'], t['fr'], t.get('g', '')) for t in gl if t.get('en') and t.get('fr') and len(t['en']) > 2]
files = sorted(glob.glob(f'{TR}/chunks/*.json'), key=lambda f: os.path.basename(f))
TU = re.compile(r"\b(tu|toi|te|ton|ta|tes)\b|\bt’", re.I)
VOUS = re.compile(r'\b(vous|votre|vos)\b', re.I)
ACC = re.compile(r'\b(etre|tres|deja|voila|apres|bientot|epee|epees|fenetre|chateau|foret|a cote|desole)\b')
JE = re.compile(r"\b(je|me|moi|mon|ma|mes)\b|\bj’|\bm’", re.I)
def party_form(sp):
    v = voices.get(sp, '')
    m = re.search(r'[Pp]arty\s*(?:→|->)\s*[^:]*:\s*(tu|vous)', v)
    return m.group(1) if m else None
def quoted(s): return ' '.join(re.findall(r'«[^»]*»', s))
seen = {}; units = []
for f in files:
    name = os.path.basename(f)[:-5]
    p = f'{TR}/fr/{name}.json'
    if not os.path.exists(p): continue
    ch = json.load(open(f, encoding='utf-8'))
    d = json.load(open(p, encoding='utf-8'))
    lv = d.get('_voices', {}) if isinstance(d.get('_voices'), dict) else {}
    for u in ch['units']:
        k = str(u['id']); fr = d.get(k)
        if fr is None or u['en'].strip() == fr.strip(): continue
        key = (u['en'], fr)
        if key in seen: seen[key]['dups'] += 1; continue
        sp = u.get('ctx', '')
        notes = []
        en = u['en']; kind = u['kind']
        outside = re.sub(r'«[^»]*»', '', fr)
        if kind in ('lib', 'text', 'print_str', 'message_dialog') and TU.search(outside):
            notes.append('narration uses tu (style: narration/help = vous)')
        pf = party_form(sp) if kind == 'question' else None
        q = quoted(fr) or fr
        if pf == 'tu' and VOUS.search(q): notes.append('party→%s is tu per sheet, line has vous' % sp)
        if pf == 'vous' and TU.search(q): notes.append('party→%s is vous per sheet, line has tu' % sp)
        if ACC.search(fr): notes.append('missing accent?')
        if kind == 'question' and JE.search(q) and '«' in fr:
            notes.append('party speaks as je? (house rule: nous)')
        rec = {'key': f'{name}#{k}', 'kind': kind, 'sp': sp, 'en': en, 'fr': fr, 'notes': notes, 'dups': 0, 'file': name, 'lv': lv}
        seen[key] = rec; units.append(rec)
jobs = [units[i:i + PER] for i in range(0, len(units), PER)]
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
    L += ['\n## Glossary (EN = FR, gender)\n'] + [f'- {a} = {b} {g}' for a, b, g in jt[:400]]
    L += ['\n## Units\n']
    cur = None
    for r in job:
        if r['file'] != cur:
            cur = r['file']; L.append(f'\n### {cur}\n')
        L.append(f"@{r['key']} [{r['kind']}] {{{r['sp']}}}" + (f" (x{r['dups']+1})" if r['dups'] else ''))
        L.append('EN: ' + r['en']); L.append('FR: ' + r['fr'])
        for no in r['notes']: L.append('Note: ' + no)
        L.append('')
    open(f'{OUT}/r{n:02d}.md', 'w', encoding='utf-8', newline='\n').write('\n'.join(L))
print(len(units), 'units ->', len(jobs), 'jobs;', sum(len(r['notes']) > 0 for r in units), 'with notes')
c = collections.Counter(no for r in units for no in r['notes']); print(c.most_common(12))
