import glob, json, os, sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.stdout.reconfigure(encoding='utf-8')
idx = json.load(open('trans/review_zh-hant/index.json', encoding='utf-8'))
cache = {}
for out in sorted(glob.glob('trans/review_zh-hant/out/r*.json')):
    for fx in json.load(open(out, encoding='utf-8')):
        old, new = fx['old'], fx['new']
        texts = []
        for f, k in idx['where'][int(fx['id'])]:
            if f not in cache: cache[f] = json.load(open(f, encoding='utf-8'))
            texts.append(cache[f].get(k, ''))
        if any(new in t for t in texts) or any(t.count(old) == 1 for t in texts):
            continue
        print(f'{fx["id"]}: {old} -> {new}  ({fx.get("why","")[:40]})')
