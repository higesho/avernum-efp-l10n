"""Split every distinct zh-hant string into review jobs: trans/review_zh-hant/jobs/rNN.txt ("id<TAB>text")."""
import glob
import json
import os

os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
N = 10
files = sorted(glob.glob('trans/zh-hant/*.json')) + sorted(glob.glob('trans_exe/zh-hant/*.json')) + \
    sorted(glob.glob('trans_scen/zh-hant/*.json'))
idx, order = {}, []
for f in files:
    f = f.replace('\\', '/')
    for k, v in json.load(open(f, encoding='utf-8')).items():
        if k.startswith('_') or not isinstance(v, str) or not v.strip():
            continue
        if v not in idx:
            idx[v] = []
            order.append(v)
        idx[v].append([f, k])
tot = sum(len(v) for v in order)
per = tot / N
jobs, acc = [[]], 0
for i, v in enumerate(order):
    if acc > per * len(jobs) and len(jobs) < N:
        jobs.append([])
    jobs[-1].append(i)
    acc += len(v)
json.dump({'texts': order, 'where': [idx[v] for v in order]},
          open('trans/review_zh-hant/index.json', 'w', encoding='utf-8'), ensure_ascii=False)
os.makedirs('trans/review_zh-hant/jobs', exist_ok=True)
for j, ids in enumerate(jobs):
    with open(f'trans/review_zh-hant/jobs/r{j:02d}.txt', 'w', encoding='utf-8', newline='\n') as fo:
        for i in ids:
            fo.write(f'{i}\t' + order[i].replace('\n', '\\n') + '\n')
    print(j, len(ids), sum(len(order[i]) for i in ids))
print(len(order), tot)
