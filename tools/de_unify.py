"""German term/wording unification after parallel translation (L10N_LANG=de)."""
import json, glob, os, re, sys
TR = sys.argv[1] if len(sys.argv) > 1 else 'trans'
SUBS = [
    (r'^Ansprechen: ', 'Gespräch: '),
    (r'Treidelweg', 'Trageweg'),
    (r'\bGazer', 'Starrer'),
    (r'Grauschimmel', 'Graumoder'),
    (r'Höhlenwissen', 'Höhlenkunde'),
    (r'Geisterkräuter|Geisteskräuter', 'Spirituelle Kräuter'),
    (r'Energiegeladene und heilende Kräuter', 'Energiekräuter und Heilkräuter'),
    (r'Energiegeladene und geistige Kräuter', 'Energiekräuter und Spirituelle Kräuter'),
    (r'energiegeladene und geistige Kräuter', 'Energiekräuter und Spirituelle Kräuter'),
    (r'Energiegeladene Kräuter', 'Energiekräuter'),
    (r'brauchen energiegeladene Kräuter', 'brauchen Energiekräuter'),
    (r'Alraunenwurzel', 'Alraunwurzel'),
    (r'Kurierelixier', 'Elixier des Kurierens'),
    (r'Gegengifttrank', 'Elixier des Kurierens'),
    (r'Lehrlingin(in)?', 'Schülerin'),
    (r'Silberdiadem', 'Silberreif'),
    (r'‚Divulge‘', '‚Enthüllt‘'),
    (r'^„Gebt preis, was Ihr wisst\.“$', '„Enthüllt.“'),
]
WHOLE = {
    'You conclude your business.': 'Ihr schließt euer Geschäft ab.',
    'Entering a friendly town heals your wounds': 'Das Betreten einer freundlichen Stadt heilt deine Wunden',
    'and restores your spell energy.': 'und stellt deine Zauberenergie wieder her.',
    'Entering a friendly town heals your wounds and restores your spell energy.':
        'Das Betreten einer freundlichen Stadt heilt deine Wunden und stellt deine Zauberenergie wieder her.',
}
def ws(en, core):
    lead = en[:len(en) - len(en.lstrip())]; trail = en[len(en.rstrip()):]
    return lead + core + trail
n = 0
for f in sorted(glob.glob(os.path.join(TR, 'chunks', '*.json'))):
    df = os.path.join(TR, 'de', os.path.basename(f))
    if not os.path.exists(df): continue
    ch = json.load(open(f, encoding='utf-8')); d = json.load(open(df, encoding='utf-8'))
    ch_ = False
    for u in ch['units']:
        k = str(u['id']); t = d.get(k)
        if t is None: continue
        o = t
        core = u['en'].strip()
        if core in WHOLE: t = ws(u['en'], WHOLE[core])
        for a, b in SUBS: t = re.sub(a, b, t)
        if t != o:
            d[k] = t; ch_ = True; n += 1
            print(os.path.basename(f)[:-5], k, '|', o.strip()[:70], '=>', t.strip()[:70])
    if ch_:
        json.dump(d, open(df, 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
print(n, 'units changed')
