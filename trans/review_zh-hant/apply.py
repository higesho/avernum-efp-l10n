"""Apply review outputs (out/rNN.json) to the current zh-hant files. A fix is applied to every place
the reviewed text came from, when its `old` occurs exactly once in the current text there.
    python -I trans/review_zh-hant/apply.py [--dry]"""
import glob
import json
import os
import sys

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.stdout.reconfigure(encoding='utf-8')
dry = '--dry' in sys.argv
idx = json.load(open('trans/review_zh-hant/index.json', encoding='utf-8'))
reject = set()
if os.path.exists('trans/review_zh-hant/reject.txt'):
    reject = {l.strip() for l in open('trans/review_zh-hant/reject.txt', encoding='utf-8') if l.strip()}
cache = {}


def load(f):
    if f not in cache:
        cache[f] = json.load(open(f, encoding='utf-8'))
    return cache[f]


done = skipped = 0
for out in sorted(glob.glob('trans/review_zh-hant/out/r*.json')):
    for fx in json.load(open(out, encoding='utf-8')):
        old, new = fx['old'], fx['new']
        if f'{old}\t{new}' in reject or old == new:
            continue
        hit = False
        for f, k in idx['where'][int(fx['id'])]:
            d = load(f)
            t = d.get(k)
            if isinstance(t, str) and t.count(old) == 1:
                d[k] = t.replace(old, new)
                hit = True
        if hit:
            done += 1
            print(f'{os.path.basename(out)[:3]} {fx["id"]}: {old} -> {new}')
        else:
            skipped += 1
if not dry:
    for f, d in cache.items():
        with open(f, 'w', encoding='utf-8', newline='\n') as fo:
            json.dump(d, fo, ensure_ascii=False, indent=1)
            fo.write('\n')
print(f'applied {done}, not found {skipped}')
