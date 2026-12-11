"""Apply term fixes to every translation of the current language (L10N_LANG).

usage:
    python -I postfix.py RULES_TSV [--dry]

RULES_TSV: one rule per line, "old<TAB>new":
    plain text        replaced everywhere it occurs
    RE:<regex>        regular expression (Python re), new may use \\1
    EXACT:<text>      only a translation that is exactly <text>
Lines starting with # are comments. The rules run in order over
trans/<lang>/*.json, trans_exe/<lang>/*.json and trans_scen/<lang>/*.json
(keys starting with "_" are skipped). Prints how often each rule matched.
"""
import json
import os
import re
import sys

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import l10n  # noqa: E402

sys.stdout.reconfigure(encoding='utf-8')
ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))


def load_rules(p):
    rules = []
    for line in open(p, encoding='utf-8'):
        line = line.rstrip('\n')
        if not line.strip() or line.startswith('#'):
            continue
        old, new = line.split('\t')
        if old.startswith('RE:'):
            rules.append(('re', re.compile(old[3:]), new, old))
        elif old.startswith('EXACT:'):
            rules.append(('exact', old[6:], new, old))
        else:
            rules.append(('text', old, new, old))
    return rules


def apply(rules, s, counts):
    for kind, old, new, key in rules:
        if kind == 'exact':
            if s == old:
                s = new
                counts[key] = counts.get(key, 0) + 1
        elif kind == 're':
            s, n = old.subn(new, s)
            counts[key] = counts.get(key, 0) + n
        elif old in s:
            counts[key] = counts.get(key, 0) + s.count(old)
            s = s.replace(old, new)
    return s


def main(argv):
    if not argv:
        print(__doc__)
        return 2
    rules = load_rules(argv[0])
    dry = '--dry' in argv
    counts = {}
    changed = 0
    for sub in ('trans', 'trans_exe', 'trans_scen'):
        d = os.path.join(ROOT, sub, l10n.L)
        if not os.path.isdir(d):
            continue
        for fn in sorted(os.listdir(d)):
            if not fn.endswith('.json'):
                continue
            p = os.path.join(d, fn)
            data = json.load(open(p, encoding='utf-8'))
            dirty = False
            for k, v in data.items():
                if k.startswith('_') or not isinstance(v, str):
                    continue
                nv = apply(rules, v, counts)
                if nv != v:
                    data[k] = nv
                    dirty = True
                    changed += 1
            if dirty and not dry:
                with open(p, 'w', encoding='utf-8', newline='\n') as f:
                    json.dump(data, f, ensure_ascii=False, indent=1)
                    f.write('\n')
    for kind, old, new, key in rules:
        print(f'{counts.get(key, 0):5d}  {key} -> {new}')
    print(f'{changed} strings {"would change" if dry else "changed"}')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
