import collections, glob, json, os, sys
import opencc
os.chdir(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
sys.stdout.reconfigure(encoding='utf-8')
cc = opencc.OpenCC('s2tw'); t2s = opencc.OpenCC('tw2s')
c = collections.Counter(); ex = {}
files = glob.glob('trans*/zh-hant/*.json') + ['trans/images_zh-hant.json']
for f in files:
    d = json.load(open(f, encoding='utf-8'))
    vals = [v for k, v in d.items() if not k.startswith('_') and isinstance(v, str)]
    if '_maps' in d: vals += list(d['_maps'].values())
    for v in vals:
        for i, ch in enumerate(v):
            if '一' <= ch <= '鿿' and cc.convert(ch) != ch and t2s.convert(cc.convert(ch)) == ch:
                c[ch] += 1; ex.setdefault(ch, v[max(0, i-6):i+6])
for ch, n in c.most_common(): print(n, ch, '->', cc.convert(ch), '|', ex[ch])
