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
  de  MacRoman (code page 10000), one byte per character: the game's own English text is
      MacRoman, so untranslated strings keep working. The game font has no glyphs above 0x7F:
      the DLL draws ä ö ü Ä Ö Ü as the game's a o u A O U plus the marks of the GDI font, and
      ß „ ‚ … with the GDI font. “ (0xD2) and ‘ ’ (0xD4/0xD5) use the game's own quote glyphs.
  fr  MacRoman like de: é è ê à ù â ô û ë ü É È Ê À ... are the game's letter plus an accent; ç î ï œ « »
      come from the GDI font. Spaces stay ASCII spaces: the DLL never breaks a line at a space before
      ! ? : ; » or after « (wrap=french), which is what the no-break spaces of French typography do.
  zh-hans, zh-hant  UTF-8: GBK and Big5 trail bytes overlap ASCII ('\', '|', '_'), UTF-8 bytes never do.
      A hanzi is three bytes. The DLL draws every non-ASCII character with the GDI font (Microsoft
      YaHei / Microsoft JhengHei). Traditional is converted from Simplified (OpenCC s2twp) and reviewed.
  ar  UTF-8, Modern Standard Arabic in logical order (two bytes per letter). The DLL ([text] rtl=1) shapes
      the letters into their contextual forms, wraps each line in logical order, then reverses it for
      display (Latin names and digits stay left to right) and right-aligns it. Harakat are dropped at
      draw time, so the text should not rely on them. Western digits 0-9.
"""
import os
import re
import unicodedata

L = os.environ.get('L10N_LANG', 'ko')

ZH = L in ('zh-hans', 'zh-hant')
AR = L == 'ar'
HI = L == 'hi'
U8 = ZH or AR  # UTF-8 game text
CHARSET = {'ko': 'EUC-KR (KS X 1001)', 'de': 'MacRoman', 'fr': 'MacRoman', 'zh-hans': 'UTF-8', 'zh-hant': 'UTF-8', 'ar': 'UTF-8',
           'hi': 'one-byte Devanagari (deva1)'}[L]
# characters of the target script: a unit without any is reported as "left in English"
NATIVE = {'ko': r'[가-힣]',
          'de': r'[äöüÄÖÜß]|\b(?:der|die|das|und|ist|nicht|ein|eine|einen|du|ich|wir|ihr|Sie|mit|zu|den|dem|auf|für|von|sich|es|hat|sind|war|nach|aus|noch|auch|hier|wird|kann)\b',
          'fr': r'[éèêàçùâîôûœÉÈÀ]|\b(?:le|la|les|des|du|un|une|et|est|pas|vous|nous|je|il|elle|ce|qui|que|dans|pour|sur|avec|au|aux|ne|sont|mais|ici|votre|vos)\b',
          'zh-hans': r'[一-鿿]', 'zh-hant': r'[一-鿿]', 'ar': r'[ء-ي]', 'hi': r'[\u0905-\u0939]'}[L]
NATIVE_RE = re.compile(NATIVE)


def left_english(en, tr):
    """True when a translation looks untranslated. Korean: no Hangul at all. Latin-script languages share
    letters and many words with English, so only a translation identical to the English counts."""
    if L == 'ko' or ZH or AR or HI:
        return not NATIVE_RE.search(tr)
    return tr.strip().lower() == en.strip().lower()

# Typographic characters the codec does not map, folded to ones it does.
NORMALIZE = str.maketrans({'～': '~', '－': '-', ' ': ' ', '–': '-', '—': '―'})


# German: no capital sharp s in MacRoman; a no-break space is 0xCA, which the game treats as a letter
NORMALIZE_DE = str.maketrans({'ẞ': 'SS', ' ': ' ', ' ': ' ', '−': '-'})
# MacRoman characters allowed in German text (the DLL draws these; anything else is a typo or a calque)
DE_EXTRA = set('äöüÄÖÜßéèêàâçëïîôûñÉÈ„“‚‘’–—…«»°§')
# French: the same MacRoman fold; quotes « » (secondary “ ”), apostrophe ’ or '
FR_EXTRA = set('éèêëàâäçîïôöùûüÿœæÉÈÊËÀÂÇÎÏÔÙÛŒÆ«»“”‘’…–—°§')
NORMALIZE_FR = str.maketrans({'\u00a0': ' ', '\u202f': ' ', '\u2009': ' ', '−': '-'})


# Chinese: a no-break space is a letter to the game; Japanese-only marks are typos
NORMALIZE_ZH = str.maketrans({'\u00a0': ' ', '\u202f': ' ', '・': '·', '•': '·'})
ZH_BANNED = set('｢｣ぁあぃいぅうぇえぉおかがきぎくぐけげこごさざしじすずせぜそぞただちぢっつづてでとどなにぬねのはばぱひびぴふぶぷへべぺほぼぽまみむめもゃやゅゆょよらりるれろゎわゐゑをんァアィイゥウェエォオカガキギクグケゲコゴサザシジスズセゼソゾタダチヂッツヅテデトドナニヌネノハバパヒビピフブプヘベペホボポマミムメモャヤュユョヨラリルレロヮワヰヱヲンヴヵヶー')


def term_used(term, tr):
    """Is the glossary translation `term` used in `tr`? German inflects nouns and adjectives
    (die Große Höhle -> in der Großen Höhle) and drops the article (Das Schloss -> im Schloss), so each
    word only has to occur with its ending trimmed."""
    if L == 'fr':
        if term in tr:
            return True
        words = re.findall(r"[\w-]+", re.sub(r"^(?:Le|La|Les|L['’])\s*", '', term))
        low = tr.lower()
        for w in words:
            w = w.lower()
            stem = re.sub(r'(?:es|s|x|e)$', '', w) if len(w) > 4 else w
            if stem not in low:
                return False
        return True
    if L == 'ar':
        # Arabic adds ال and attached prepositions (بالإمبراطورية، للإمبراطورية), changes case endings
        # (الأفيرنيون / الأفيرنيين) and the article of a construct state: compare word stems.
        if term in tr:
            return True
        def stems(w):
            out = set()
            for pre in ('', 'ال', 'لل', 'وال', 'فال', 'بال', 'كال', 'و', 'ف', 'ب', 'ل'):
                if w.startswith(pre) and len(w) - len(pre) >= 2:
                    x = w[len(pre):]
                    out.add(re.sub(r'(?:ون|ين|ان|ات|ة|ه|ي|ا)$', '', x) if len(x) > 3 else x)
            return out
        have = set().union(*[stems(w) for w in re.findall(r'[ء-ي]+', tr)] or [set()])
        return all(stems(w) & have for w in re.findall(r'[ء-ي]+', term))
    if HI:
        # Hindi inflects (oblique and plural: गोबलिन / गोबलिनों, किला / किले): compare words without the vowel
        # signs and nasal marks at their end
        tr = unicodedata.normalize('NFC', tr)
        term = unicodedata.normalize('NFC', term)
        if term in tr:
            return True
        def stem(w):
            x = re.sub(r'[\u093E-\u094C\u0901\u0902]+$', '', w)
            return x if len(x) >= 2 else w
        have = tr
        return all(stem(w) in have for w in re.findall(r'[\u0900-\u0963]+', term))
    if L != 'de':
        return term in tr
    if term in tr:
        return True
    words = re.findall(r"[\w'’-]+", re.sub(r'^(?:Der|Die|Das|Den|Dem|Des) ', '', term))
    low = tr.lower()
    for w in words:
        w = w.lower()
        stem = re.sub(r'(?:e|en|er|es|em|n|s)$', '', w) if len(w) > 4 else w
        if stem not in low:
            return False
    return True


# Arabic: letters, tatweel, harakat (dropped by the DLL), Arabic punctuation, quotes and dashes the GDI font draws
AR_ALLOWED = set(chr(c) for c in range(0x0621, 0x063B)) | set(chr(c) for c in range(0x0640, 0x0653)) | set('،؛؟٪«»“”‘’…–—°')
NORMALIZE_AR = str.maketrans({'\u00a0': ' ', '\u202f': ' ', '\u2009': ' ', '−': '-', 'ی': 'ي', 'ک': 'ك'})

# Hindi: one byte per code point (the DLL's encoding=deva1). Byte 0x80 + k is U+0900 + k, except slots of code
# points Hindi never uses, which carry punctuation; 0xD0-0xD5 are the same dashes and quotes as in MacRoman.
HI_SLOTS = {0x80: '\u200c', 0x84: '\u200d', 0xD0: '–', 0xD1: '—', 0xD2: '“', 0xD3: '”', 0xD4: '‘', 0xD5: '’', 0xD6: '…'}
HI_DEC = {b: HI_SLOTS.get(b, chr(0x0900 + b - 0x80)) for b in range(0x80, 0x100)}
HI_ENC = {c: b for b, c in HI_DEC.items()}
# characters a translation may use: Devanagari without the Vedic, Sindhi and other non-Hindi signs (and ॐ),
# the punctuation slots
HI_ALLOWED = (set(chr(c) for c in range(0x0901, 0x0904)) | set(chr(c) for c in range(0x0905, 0x093A)) |
              set(chr(c) for c in range(0x093C, 0x094E)) | set(chr(c) for c in range(0x0960, 0x0971)) |
              set(HI_SLOTS.values()))
NORMALIZE_HI = str.maketrans({'\u00a0': ' ', '\u202f': ' ', '\u2009': ' ', '−': '-', '«': '“', '»': '”'})


def enc(s):
    """str -> game bytes. Raises UnicodeEncodeError for characters the game cannot show."""
    if HI:
        out = bytearray()
        for i, ch in enumerate(unicodedata.normalize('NFC', s).translate(NORMALIZE_HI)):
            o = ord(ch)
            if o < 0x80:
                out.append(o)
            elif 0xDC80 <= o <= 0xDCFF:  # original MacRoman byte kept by errors='surrogateescape'
                out.append(o - 0xDC00)
            elif ch in HI_ALLOWED:
                out.append(HI_ENC[ch])
            else:
                raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not allowed in Hindi text (Devanagari, “ ” ‘ ’ … – — only)')
        return bytes(out)
    if AR:
        out = bytearray()
        for i, ch in enumerate(s.replace('ى\u0654', 'ئ').translate(NORMALIZE_AR)):
            o = ord(ch)
            if o < 0x80:
                out.append(o)
            elif 0xDC80 <= o <= 0xDCFF:  # original MacRoman byte kept by errors='surrogateescape'
                out.append(o - 0xDC00)
            elif ch in AR_ALLOWED:
                out += ch.encode('utf-8')
            else:
                raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not allowed in Arabic text (presentation forms, '
                                         'Persian letters and Arabic-Indic digits are not used)')
        return bytes(out)
    if ZH:
        out = bytearray()
        for i, ch in enumerate(s.translate(NORMALIZE_ZH)):
            o = ord(ch)
            if 0xDC80 <= o <= 0xDCFF:  # original MacRoman byte kept by errors='surrogateescape'
                out.append(o - 0xDC00)
            elif o >= 0x10000 or 0x80 <= o < 0xA0 or ch in ZH_BANNED:
                raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not allowed in Chinese text')
            else:
                out += ch.encode('utf-8')
        return bytes(out)
    if L in ('de', 'fr'):
        s = s.translate(NORMALIZE_DE if L == 'de' else NORMALIZE_FR)
        extra = DE_EXTRA if L == 'de' else FR_EXTRA
        out = bytearray()
        for i, ch in enumerate(s):
            o = ord(ch)
            if o < 0x80:
                out.append(o)
            elif 0xDC80 <= o <= 0xDCFF:
                out.append(o - 0xDC00)
            elif ch in extra:
                out += ch.encode('mac_roman')
            else:
                raise UnicodeEncodeError(CHARSET, s, i, i + 1, 'not allowed in %s text' % ('German' if L == 'de' else 'French'))
        return bytes(out)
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
    if HI:
        return ''.join(chr(c) if c < 0x80 else HI_DEC[c] for c in b)
    if U8:
        return b.decode('utf-8', errors='replace')
    return b.decode('mac_roman' if L in ('de', 'fr') else 'cp949', errors='replace')


# translation job files: trans/jobs, trans_exe/jobs, trans_scen/jobs for Korean (the first language), jobs_<lang> for others
JOBS = 'jobs' if L == 'ko' else 'jobs_' + L
# exe string table of this language (repository root)
EXE_TSV = 'exe_strings.tsv' if L == 'ko' else 'exe_strings_%s.tsv' % L


def path(tdir, name):
    """glossary.json -> TRANS_DIR/glossary_<lang>.json (same for voices, known, gloss_out)."""
    base, ext = os.path.splitext(name)
    return os.path.join(tdir, f'{base}_{L}{ext}')


METRIC = {'ko': r'미터|센티|킬로', 'de': r'\b(?:Meter|Zentimeter|Kilometer|Millimeter)\b|\d\s?(?:m|cm|km)\b',
          'fr': r'\b(?:mètres?|centimètres?|kilomètres?|millimètres?)\b|\d\s?(?:m|cm|km)\b',
          'hi': r'मीटर|किलोमीटर|सेंटीमीटर|मिलीमीटर|\d\s?(?:m|cm|km|मी|सेमी|किमी)(?![\u0900-\u097F\w])',
          'ar': r'(?<![ء-ي])(?:[وبل]?ال)?(?:(?:متر|أمتار|كيلومتر|سنتيمتر)(?:ًا|ا|ات)?|سم|كم)(?![ء-ي])', 'zh-hans': r'[\d一二三四五六七八九十百千几数]\s*(?:米|公里|厘米|公尺)', 'zh-hant': r'[\d一二三四五六七八九十百千幾數]\s*(?:米|公里|釐米|公尺)'}[L]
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
    if L == 'de':
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*„', tr):
            errs.append(f'{i}: the whole English is speech (_..._) but the German does not start with „')
        if tr.count('„') != tr.count('“'):
            errs.append(f'{i}: „ and “ are not paired ({tr.count("„")} vs {tr.count("“")})')
        if tr.count('‚') != tr.count('‘'):
            errs.append(f'{i}: ‚ and ‘ are not paired')
        if '  ' in tr.strip() and '  ' not in en.strip():
            errs.append(f'{i}: two spaces in a row')
        m = re.search(r"\b[A-Z][a-zäöü]+['’]s\s+[A-ZÄÖÜ]|\bSinn mach", tr)
        if m:
            errs.append(f'{i}: English-style {m.group(0)!r} (genitive without apostrophe: Raistlins; ergibt Sinn)')
        m = re.search(r'\b(?:fur|uber|Schlussel|konnen|mussen|naturlich|grosse?n?|heisst|Strasse)\b', tr)
        if m:
            errs.append(f'{i}: umlaut or ß missing in {m.group(0)!r}')
    if L == 'fr':
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*«', tr):
            errs.append(f'{i}: the whole English is speech (_..._) but the French does not start with «')
        errs += [f'{i}: {e}' for e in fr_errors(tr)]
        if '  ' in tr.strip() and '  ' not in en.strip():
            errs.append(f'{i}: two spaces in a row')
    if AR:
        errs += [f'{i}: {e}' for e in ar_errors(tr)]
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*«', tr):
            errs.append(f'{i}: the whole English is speech (_..._) but the Arabic does not start with «')
        if '  ' in tr.strip() and '  ' not in en.strip():
            errs.append(f'{i}: two spaces in a row')
    if HI:
        errs += [f'{i}: {e}' for e in hi_errors(tr)]
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*“', tr):
            errs.append(f'{i}: the whole English is speech (_..._) but the Hindi does not start with “')
        if '  ' in tr.strip() and '  ' not in en.strip():
            errs.append(f'{i}: two spaces in a row')
    if ZH:
        errs += [f'{i}: {e}' for e in zh_errors(tr)]
        q = '“' if L == 'zh-hans' else '「'
        if re.fullmatch(r'\s*_[^_]*_\s*', en) and not re.match(r'\s*' + q, tr):
            errs.append(f'{i}: the whole English is speech (_..._) but the translation does not start with {q}')
    return errs


# Chinese punctuation: full-width after hanzi; quotes “ ” ‘ ’ (Simplified) or 「 」 『 』 (Traditional)
ZH_HALF_AFTER_HAN = re.compile(r'[一-鿿”」』][,.!?:;()]|[,!?;]\s*[一-鿿]|\.(?=[一-鿿])')


def zh_errors(tr):
    errs = []
    m = ZH_HALF_AFTER_HAN.search(tr)
    if m:
        errs.append(f'half-width punctuation next to hanzi {m.group(0)!r} (use ，。！？：；（）)')
    if ('...' in tr and NATIVE_RE.search(tr)) or '。。' in tr:
        errs.append('ellipsis must be …… (two U+2026)')
    if L == 'zh-hans':
        if re.search('[「」『』]', tr):
            errs.append('「」『』 are Traditional/Japanese quotes: use “ ” and ‘ ’')
        if tr.count('“') != tr.count('”') or tr.count('‘') != tr.count('’'):
            errs.append('“ ” or ‘ ’ not paired')
    else:
        if re.search('[“”]', tr):
            errs.append('use 「 」 (and 『 』 inside) for quotes in Traditional Chinese, not “ ”')
        if tr.count('「') != tr.count('」') or tr.count('『') != tr.count('』'):
            errs.append('「 」 or 『 』 not paired')
    if re.search(r'[一-鿿] +[一-鿿]', tr):
        errs.append('space between hanzi')
    return errs


# French typography: a space inside « » and before ! ? ; : (the DLL keeps them on the line)
FR_NOSPACE_BEFORE = re.compile(r"[^\s!?.…«(\[%$\d][!?;]|[^\s.…«(\[%$\d]:(?=\s|$)|«(?!\s)|(?<!\s)»")


def fr_errors(tr):
    errs = []
    if tr.count('«') != tr.count('»'):
        errs.append(f'« and » are not paired ({tr.count("«")} vs {tr.count("»")})')
    if tr.count('“') != tr.count('”'):
        errs.append('“ and ” are not paired')
    # the English game title keeps its own colon
    m = FR_NOSPACE_BEFORE.search(tr.replace('Avernum: Escape', 'Avernum Escape'))
    if m:
        errs.append(f'French spacing {m.group(0)!r}: a space before ! ? ; : and inside « »')
    m = re.search(r'„|‚|(?<![\w’\'])\'\w[^\']*\'(?![\w’])', tr)
    if m:
        errs.append(f'quote {m.group(0)!r}: use « » (and “ ” inside them)')
    m = re.search(r'\b(?:etre|tres|deja|voila|apres|bientot|epee|epees|fenetre|chateau|foret)\b', tr)
    if m:
        errs.append(f'accent missing in {m.group(0)!r}')
    if re.search(r'[A-Za-z]\s+[,.](?:\s|$)', tr):
        errs.append('space before , or .')
    return errs


# Arabic typography and the religion rules (the game's faiths are all fictional)
AR_LATIN_PUNCT = re.compile(r'[ء-ي][\s»”]*[?,;]|[?,;]\s*[ء-ي]')
AR_SPACE_BEFORE = re.compile(r'[ء-ي»”]\s+[،؛؟!.:](?!\.)')
AR_ISLAMIC = re.compile(r'(?<![ء-ي])(?:[وفبل]?الله|اللهم|إن ?شاء ?الله|الحمد ?لله|سبحان ?الله|بسم ?الله|ما ?شاء ?الله)(?![ء-ي])')
AR_RITUAL = re.compile(r'(?<![ء-ي])(?:[وفبل]|لل)?(?:ال)?(?:صلاة|صلوات|وضوء|مسجد|مساجد|إمام|قرآن|سورة|نبي|أنبياء|حج)(?![ء-ي])')


def ar_errors(tr):
    errs = []
    m = AR_LATIN_PUNCT.search(tr)
    if m:
        errs.append(f'Latin punctuation next to Arabic {m.group(0)!r} (use ؟ ، ؛)')
    if tr.count('«') != tr.count('»'):
        errs.append(f'« and » are not paired ({tr.count("«")} vs {tr.count("»")})')
    if tr.count('“') != tr.count('”'):
        errs.append('“ and ” are not paired')
    m = AR_SPACE_BEFORE.search(tr)
    if m:
        errs.append(f'space before punctuation {m.group(0)!r}')
    m = re.search(r'(?<![ء-ي])و\s+(?=[ء-ي])', tr)
    if m:
        errs.append('the conjunction و is written joined to the next word (وذهب, not و ذهب)')
    m = AR_ISLAMIC.search(tr)
    if m:
        errs.append(f'Islamic name or formula {m.group(0)!r}: the gods of this game are fictional (إله / آلهة)')
    m = AR_RITUAL.search(tr)
    if m:
        errs.append(f'Islamic ritual word {m.group(0)!r} for a fictional faith (use دعاء، معبد، مزار، كاهن...)')
    m = re.search(r'[٠-٩۰-۹]', tr)
    if m:
        errs.append('Arabic-Indic digits: this patch uses 0-9')
    return errs


# Hindi typography and the religion / caste rules (game-localization skill, target/hi/guide.md section 8).
# Python's \b fails on Devanagari (vowel signs are not \w): use these boundaries.
HB = r'(?<![\u0900-\u0963\u0966-\u097F])'
HE = r'(?![\u0900-\u0963\u0966-\u097F])'
HM = r'(?:ओं|ओ|[\u0901\u0902\u093E-\u094C])*'
HI_SPACE_BEFORE = re.compile(r'[\u0900-\u097F”’]\s+[।?!,;:.](?![.:])')
HI_PERIOD = re.compile(r'(?<=[\u0900-\u0963])\.(?=\s|$|[”’)])')
HI_GOD = re.compile(HB + r'(?:भगवान|ईश्वर|परमेश्वर|परमात्मा|प्रभु|ख़ुदा|अल्लाह)' + HM + HE)
HI_DEITY = re.compile(HB + r'(?:राम|कृष्ण|शिव|महादेव|विष्णु|नारायण|ब्रह्मा|दुर्गा|गणेश|हनुमान|सरस्वती|पार्वती|इंद्र|इन्द्र|यमराज|कामदेव|सूर्यदेव|अग्निदेव)(?:जी)?' + HE)
HI_FORMULA = re.compile(r'ॐ|स्वस्तिक|हरि ?ओम|जय श्री|नमः शिवाय|हर हर महादेव|जय माता दी|राम[- ]राम|हे राम|तथास्तु|इंशा ?अल्लाह|सत श्री अकाल|आमीन')
HI_RITUAL = re.compile(HB + r'(?:आरती|प्रसाद|तिलक|हवन|यज्ञ|अभिषेक|भजन|कीर्तन|व्रत|पूजा-पाठ|पंडित|पुरोहित|ऋषि|मुनि|संन्यासी|मोक्ष|निर्वाण|यमलोक|पाताल|अधोलोक)' + HM + HE)
HI_FAITH = re.compile(HB + r'(?:नमाज़?|मस्जिद|इमाम|क़ुरान|कुरान|जन्नत|पैग़?ंबर|गुरुद्वारा|लंगर|तीर्थंकर|भिक्षु|चर्च(?!ा)|पादरी|बाइबिल|मसीह)' + HM + HE)
HI_CASTE = re.compile(HB + r'(?:ब्राह्मण|क्षत्रिय|वैश्य|शूद्र|दलित|अछूत|हरिजन|चांडाल|जनजाति|आदिवासी|बनिया|राजपूत|वर्ण)' + HM + HE)
HI_CREATURE = re.compile(HB + r'(?:असुर|किन्नर|अप्सरा|अमृत|म्लेच्छ)' + HM + HE + r'|पवित्र गाय|गोहत्या|गोमाता|गौ ?रक्षक')


def hi_errors(tr):
    errs = []
    tr = unicodedata.normalize('NFC', tr)
    if '।।' in tr:
        errs.append('two dandas: use ॥ or one ।')
    m = HI_SPACE_BEFORE.search(tr)
    if m:
        errs.append(f'space before punctuation {m.group(0)!r}')
    m = HI_PERIOD.search(tr)
    if m:
        errs.append('a Hindi sentence ends with । (danda), not "."')
    if tr.count('“') != tr.count('”'):
        errs.append(f'“ and ” are not paired ({tr.count("“")} vs {tr.count("”")})')
    m = re.search(r'[०-९]', tr)
    if m:
        errs.append('Devanagari digits: this patch uses 0-9')
    m = re.search(r'(?<![\u0915-\u0939\u093C])[\u093E-\u094C]|[\u093E-\u094C]{2}', tr)
    if m:
        errs.append(f'vowel sign without a consonant or doubled near {tr[max(0, m.start() - 3):m.end() + 2]!r}')
    for rx, what in ((HI_GOD, 'real-God word (fictional gods: देवता / देवी / the god\'s name)'),
                     (HI_DEITY, 'name of a real deity'), (HI_FORMULA, 'sacred formula or symbol'),
                     (HI_RITUAL, 'Hindu ritual word for a fictional faith (use प्रार्थना, पूजा करना, मंदिर, पुजारी...)'),
                     (HI_FAITH, 'word of a real religion'), (HI_CASTE, 'caste word for a fictional class or people'),
                     (HI_CREATURE, 'creature or cow-politics word (see STYLE_hi.md)')):
        m = rx.search(tr)
        if m:
            errs.append(f'{what}: {m.group(0)!r}')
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
    if ZH:
        errs += [f'{k}: {e}' for e in zh_errors(tr)]
    if L == 'fr':
        errs += [f'{k}: {e}' for e in fr_errors(tr)]
    if AR:
        errs += [f'{k}: {e}' for e in ar_errors(tr)]
    if HI:
        errs += [f'{k}: {e}' for e in hi_errors(tr)]
    return errs
