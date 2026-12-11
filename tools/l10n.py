"""Target-language settings shared by the tools.

The language comes from the environment variable L10N_LANG (default: ko).
Translations of a language live in <TRANS_DIR>/<lang>/, and the per-language
glossary, voice notes and known strings in <TRANS_DIR>/glossary_<lang>.json,
voices_<lang>.json and known_<lang>.json.

Game encoding per language (the bytes written into the game's script files and
the exe string table; the DLL decodes the same way, see avernum_l10n.ini):
  ko  EUC-KR (KS X 1001): every non-ASCII character is two bytes, both 0xA1-0xFE,
      so no byte collides with the ASCII characters the game treats specially
      ('_', '|', '"', ...). Hangul syllables outside the 2,350 of KS X 1001 are
      reported as errors: rephrase or transliterate them.
"""
import os
import re

L = os.environ.get('L10N_LANG', 'ko')

CHARSET = {'ko': 'EUC-KR (KS X 1001)'}[L]
# characters of the target script: a unit without any is reported as "left in English"
NATIVE = {'ko': r'[가-힣]'}[L]
NATIVE_RE = re.compile(NATIVE)

# Typographic characters the codec does not map, folded to ones it does.
NORMALIZE = str.maketrans({'～': '~', '－': '-', ' ': ' ', '–': '-', '—': '―'})


def enc(s):
    """str -> game bytes. Raises UnicodeEncodeError for characters the game cannot show."""
    s = s.translate(NORMALIZE)
    out = bytearray()
    for i, ch in enumerate(s):
        o = ord(ch)
        if o < 0x80:
            out.append(o)
            continue
        if 0xDC80 <= o <= 0xDCFF:  # original byte kept by errors='surrogateescape' (MacRoman quotes)
            out.append(o - 0xDC00)
            continue
        try:
            b = ch.encode('cp949')
        except UnicodeEncodeError:
            raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not in ' + CHARSET)
        # CP949's extension (UHC) uses trail bytes 0x41-0xA0 that collide with ASCII: refuse it.
        if len(b) != 2 or b[0] < 0xA1 or b[1] < 0xA1 or b[0] == 0xFF or b[1] == 0xFF:
            raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not in ' + CHARSET)
        out += b
    return bytes(out)


def enc_len(s):
    return len(enc(s))


def enc_lossy(s):
    """Like enc(), but replaces unmappable characters with '?'."""
    out = bytearray()
    for ch in s:
        try:
            out += enc(ch)
        except UnicodeEncodeError:
            out += b'?'
    return bytes(out)


def dec(b):
    return b.decode('cp949', errors='replace')


def path(tdir, name):
    """glossary.json -> TRANS_DIR/glossary_<lang>.json (same for voices, known, gloss_out)."""
    base, ext = os.path.splitext(name)
    return os.path.join(tdir, f'{base}_{L}{ext}')


METRIC = {'ko': r'미터|센티|킬로'}[L]
# particle markers resolved by the DLL after a run-time value ({A/B}: A after a final consonant)
MARKERS = {'{이/가}', '{을/를}', '{은/는}', '{과/와}', '{으로/로}', '{아/야}', '{이나/나}', '{이에요/예요}',
           '{이라는/라는}', '{}'}
MARKER_RE = re.compile(r'\{[^{}]{0,12}\}')
FULLWIDTH = re.compile(r'[。、！？（）「」『』【】：；，．～]')


def check_style(u, en, tr):
    """Language-specific errors for one translated script unit."""
    errs = []
    i = u['id']
    if L == 'ko':
        for m in MARKER_RE.findall(tr):
            if m not in MARKERS:
                errs.append(f'{i}: 不明な助詞マーカー {m}（使えるのは ' + ' '.join(sorted(MARKERS)) + '）')
        if u['kind'] == 'print_named_str' and not tr.startswith('{'):
            errs.append(f'{i}: print_named_str の訳は助詞マーカー（{{은/는}} など、助詞なしは {{}}）で始める')
        m = FULLWIDTH.search(tr)
        if m:
            errs.append(f'{i}: 全角の記号 {m.group(0)!r} がある（韓国語は半角の . , ! ? ( ) と “ ” を使う）')
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*“', tr):
            errs.append(f'{i}: 原文全体が台詞（_…_）なのに “ ” で囲まれていない')
        if '  ' in tr.strip() and '  ' not in en.strip():
            errs.append(f'{i}: 空白が2つ続いている')
    return errs


def marker_errors(k, tr):
    """Particle-marker and full-width-symbol errors (exe and scenario strings)."""
    errs = []
    if L == 'ko':
        for m in MARKER_RE.findall(tr):
            if m not in MARKERS:
                errs.append(f'{k}: 不明な助詞マーカー {m}')
        m = FULLWIDTH.search(tr)
        if m:
            errs.append(f'{k}: 全角の記号 {m.group(0)!r} がある')
    return errs
