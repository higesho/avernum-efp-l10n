"""Apply German review fixes: work/review_de/out/r*.json -> trans/de. --dry prints; reject list in work/review_de/reject.txt (keys)."""
import json, glob, os, re, sys
sys.path.insert(0, os.path.dirname(__file__)); import l10n
TR = 'trans'; dry = '--dry' in sys.argv
reject = set()
if os.path.exists('work/review_de/reject.txt'):
    reject = {l.split()[0] for l in open('work/review_de/reject.txt', encoding='utf-8') if l.strip() and not l.startswith('#')}
manual = json.load(open('work/review_de/manual.json', encoding='utf-8')) if os.path.exists('work/review_de/manual.json') else {}
fixes = {}
for f in sorted(glob.glob('work/review_de/out/r*.json')):
    for x in json.load(open(f, encoding='utf-8')):
        fixes[x['key']] = x
for k, v in manual.items(): fixes[k] = {'key': k, 'type': 'manual', 'why': 'manual', 'de': v}
# index: (en, old de) -> all keys
data = {}; enmap = {}; occ = {}
for f in glob.glob(f'{TR}/chunks/*.json'):
    name = os.path.basename(f)[:-5]
    ch = json.load(open(f, encoding='utf-8')); d = json.load(open(f'{TR}/de/{name}.json', encoding='utf-8'))
    data[name] = d
    for u in ch['units']:
        k = f"{name}#{u['id']}"; enmap[k] = u['en']
        if str(u['id']) in d: occ.setdefault((u['en'], d[str(u['id'])]), []).append(k)
def ws(s): return (s[:len(s) - len(s.lstrip())], s[len(s.rstrip()):])
bad = 0; applied = 0; log = []
for key, x in fixes.items():
    if key in reject: continue
    if key not in enmap: print('NOKEY', key); bad += 1; continue
    name, i = key.split('#'); en = enmap[key]; old = data[name].get(i); new = x['de']
    if old is None: print('NOOLD', key); bad += 1; continue
    if new == old: continue
    if ws(new) != ws(en) and ws(old) == ws(en):
        new = ws(en)[0] + new.strip() + ws(en)[1]
    err = []
    if new.count('„') != new.count('“'): err.append('„“ unpaired')
    if new.count('‚') != new.count('‘'): err.append('‚‘ unpaired')
    if '  ' in new.strip(): err.append('double space')
    try: l10n.enc(new)
    except Exception as e: err.append('enc ' + str(e)[:40])
    if err: print('ERR', key, err, new[:80]); bad += 1; continue
    keys = occ.get((en, old), [key])
    for k2 in keys:
        n2, i2 = k2.split('#'); data[n2][i2] = new; applied += 1
    log.append(f"[{x['type']}] {key} (x{len(keys)}) {x['why']}\n  EN: {en.strip()}\n  OLD: {old.strip()}\n  NEW: {new.strip()}\n")
open('work/review_de/applied_log.txt', 'w', encoding='utf-8').write('\n'.join(log))
if not dry:
    for name, d in data.items():
        json.dump(d, open(f'{TR}/de/{name}.json', 'w', encoding='utf-8'), ensure_ascii=False, indent=1)
print(len(fixes), 'fixes;', applied, 'units applied;', bad, 'bad', '(dry)' if dry else '')
