import collections, glob, json, os, re, sys
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.stdout.reconfigure(encoding='utf-8')
c = collections.Counter()
pat = re.compile(sys.argv[1])
for f in glob.glob('trans*/zh-hant/*.json'):
    for k, v in json.load(open(f, encoding='utf-8')).items():
        if k.startswith('_') or not isinstance(v, str):
            continue
        for m in pat.finditer(v):
            c[v[max(0, m.start() - int(sys.argv[2] if len(sys.argv) > 2 else 2)):m.end() + 1].replace('\n', ' ')] += 1
print(len(c), ' '.join(f'{w}{n}' for w, n in sorted(c.items(), key=lambda x: -x[1])))
