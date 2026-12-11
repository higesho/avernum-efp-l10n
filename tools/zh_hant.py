"""Make the Traditional Chinese (zh-hant, Taiwan) files from the Simplified Chinese ones.

    python -I tools/zh_hant.py

OpenCC s2tw (Taiwan character forms; vocabulary comes from trans/postfix_zh-hant.tsv), then quotes “ ” -> 「 」, ‘ ’ -> 『 』 inside them and 「 」 elsewhere.
Reads every zh-hans file and writes its zh-hant twin; keys and English stay as they are:
    trans/zh-hans/*.json, trans_exe/zh-hans/*.json, trans_scen/zh-hans/*.json (and jobs_zh-hans/)
    trans/gloss_out_zh-hans/*.json, trans/glossary_zh-hans.json, trans/known_zh-hans.json,
    trans/voices_zh-hans.json, trans/images_zh-hans.json, exe_strings_zh-hans.tsv
The rules in trans/postfix_zh-hant.tsv (Taiwan wording and the characters s2tw gets wrong) are
applied to every converted string, glossary and job files included. Then apply the review fixes:
python -I trans/review_zh-hant/apply.py, and run the usual checks.
"""
import glob
import json
import os
import sys

import opencc

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import postfix  # noqa: E402

CC = opencc.OpenCC('s2tw')   # characters only: s2twp's phrase table is IT vocabulary (通過→透過, 的士兵→計程車兵, 遠程→遠端)
RULES = postfix.load_rules(os.path.join(postfix.ROOT, 'trans', 'postfix_zh-hant.tsv'))
COUNTS = {}


def quotes(s):
    # “ ” -> 「 」; ‘ ’ -> 『 』 inside 「 」, else 「 」 (Taiwan uses 「 」 for the outer level)
    out, depth, single = [], 0, []
    for ch in s:
        if ch == '“':
            depth += 1
            out.append('「')
        elif ch == '”':
            depth = max(0, depth - 1)
            out.append('」')
        elif ch == '‘':
            single.append(depth > 0)
            out.append('『' if single[-1] else '「')
        elif ch == '’':
            out.append('』' if (single.pop() if single else True) else '」')
        else:
            out.append(ch)
    return ''.join(out)


def conv(s):
    return postfix.apply(RULES, quotes(CC.convert(s)), COUNTS)


def walk(v):
    if isinstance(v, str):
        return conv(v)
    if isinstance(v, list):
        return [walk(x) for x in v]
    if isinstance(v, dict):
        return {('zh-hant' if k == 'zh-hans' else k): (walk(x) if k != 'en' else x) for k, x in v.items()}
    return v


def json_file(src, dst):
    d = json.load(open(src, encoding='utf-8'))
    os.makedirs(os.path.dirname(dst) or '.', exist_ok=True)
    with open(dst, 'w', encoding='utf-8', newline='\n') as f:
        json.dump(walk(d), f, ensure_ascii=False, indent=1)
        f.write('\n')


def tsv_file(src, dst):
    lines = open(src, encoding='utf-8', newline='').read().split('\n')
    out = []
    for i, l in enumerate(lines):
        c = l.split('\t')
        if i == 0:
            c = ['zh-hant' if x == 'zh-hans' else x for x in c]
        elif len(c) >= 5 and c[4]:
            c[4] = conv(c[4])
        out.append('\t'.join(c))
    open(dst, 'w', encoding='utf-8', newline='').write('\n'.join(out))


def main():
    pairs = []
    for d in ('trans', 'trans_exe', 'trans_scen'):
        for sub in ('zh-hans', 'jobs_zh-hans'):   # jobs hold the glossary the checks compare with
            for f in sorted(glob.glob(f'{d}/{sub}/*.json')):
                pairs.append((f, f.replace('zh-hans', 'zh-hant')))
    for f in sorted(glob.glob('trans/gloss_out_zh-hans/*.json')):
        pairs.append((f, f.replace('zh-hans', 'zh-hant')))
    for n in ('glossary', 'known', 'voices', 'images'):
        f = f'trans/{n}_zh-hans.json'
        if os.path.exists(f):
            pairs.append((f, f.replace('zh-hans', 'zh-hant')))
    for src, dst in pairs:
        json_file(src.replace('\\', '/'), dst.replace('\\', '/'))
    tsv_file('exe_strings_zh-hans.tsv', 'exe_strings_zh-hant.tsv')
    print(len(pairs) + 1, 'files written')


if __name__ == '__main__':
    sys.exit(main())
