"""Arabic text -> visual order with contextual forms, for drawing with a plain left-to-right text API
(Pillow without libraqm). The same rules as the DLL's shape_arabic + reorder_line:
letters take their presentation forms (tools/arabic_forms.json, made by mk_arabic_table.py), lam + alef
become one ligature, harakat are dropped, then the line is reversed while runs of Latin letters and
digits keep their order and brackets are mirrored.

    from arabic_visual import visual
    draw.text(xy, visual('برج السحرة'), font=f)
"""
import json
import os

_d = json.load(open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'arabic_forms.json'), encoding='utf-8'))
FORMS = {int(k, 16): v for k, v in _d['forms'].items()}        # letter -> [isolated, final, initial, medial]
LAMALEF = {int(k, 16): v for k, v in _d['lamalef'].items()}    # alef variant -> [isolated, final]
MIRROR = dict(zip('()[]{}<>«»', ')(][}{><»«'))


def _joins_next(c):
    return c == 0x0640 or (c in FORMS and FORMS[c][2] != 0)


def _joins_prev(c):
    return c == 0x0640 or (c in FORMS and FORMS[c][1] != 0)


def shape(s):
    cps = [ord(c) for c in s if not (0x064B <= ord(c) <= 0x065F or ord(c) == 0x0670)]
    out = []
    prev = 0
    i = 0
    while i < len(cps):
        c = cps[i]
        f = FORMS.get(c)
        if not f:
            out.append(c)
            prev = c
            i += 1
            continue
        jp = _joins_next(prev) and _joins_prev(c)
        if c == 0x0644 and i + 1 < len(cps) and cps[i + 1] in LAMALEF:
            out.append(LAMALEF[cps[i + 1]][1 if jp else 0])
            prev = cps[i + 1]
            i += 2
            continue
        nxt = cps[i + 1] if i + 1 < len(cps) else 0
        jn = _joins_next(c) and _joins_prev(nxt)
        out.append(f[3] if jp and jn else f[1] if jp else f[2] if jn else f[0])
        prev = c
        i += 1
    return ''.join(chr(c) for c in out)


def _is_ltr(ch):
    o = ord(ch)
    if o < 0x80:
        return ch.isalnum()
    return not (0x0590 <= o <= 0x08FF or 0xFB1D <= o <= 0xFEFC) and 0xC0 <= o < 0x2000


def _is_rtl(ch):
    o = ord(ch)
    return 0x0590 <= o <= 0x08FF or 0xFB1D <= o <= 0xFEFC


def reorder(s):
    """Visual order of one line, right-to-left base."""
    out = []
    i = 0
    while i < len(s):
        if _is_ltr(s[i]):
            j, last = i + 1, i
            while j < len(s):
                if _is_ltr(s[j]):
                    last = j
                elif _is_rtl(s[j]):
                    break
                j += 1
            out.insert(0, s[i:last + 1])
            i = last + 1
        else:
            out.insert(0, MIRROR.get(s[i], s[i]))
            i += 1
    return ''.join(out)


def visual(s):
    return reorder(shape(s))


if __name__ == '__main__':
    import sys
    sys.stdout.reconfigure(encoding='utf-8')
    for t in sys.argv[1:]:
        v = visual(t)
        print(t, '->', v, ' '.join('%04X' % ord(c) for c in v))
