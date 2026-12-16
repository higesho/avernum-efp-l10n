# Glossary job (English → Arabic) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ar.md` — the Arabic style sheet. Sections 3, 5, 6, 7, 8, 9 and 10 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_ar\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum → حصن أفيرنوم, so "Fort Avernum Gate" → "بوابة حصن أفيرنوم").

## What to write
`REPO\trans\gloss_out_ar\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "ar": "حصن أفيرنوم", "keep": true, "g": "m"},
{"en": "Iron Sword", "ar": "سيف حديدي", "keep": true, "g": "m"},
{"en": "Healing Potion", "ar": "جرعة شفاء", "keep": true, "g": "f"},
{"en": "iron", "ar": "حديد", "keep": false, "g": "m"}
]
```
- `ar`: the Arabic term, singular (plural if the English is a plural name). Names that are definite in Arabic keep ال
  (الكهف العظيم، القلعة، برج السحرة); item names are indefinite (سيف حديدي).
  Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `g`: grammatical gender of the Arabic noun (head of the phrase): "m", "f", or "mpl"/"fpl" for plural names;
  for a person's name, the person's gender ("m"/"f") if known, else "".
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in bytes (an Arabic letter is 2 bytes, a space or ASCII 1). Stay within it:
  choose a shorter natural wording, never cut a word in half.
- Item names (`it_name`) are Arabic noun phrases, noun first, adjective after: سيف عريض فولاذي، جرعة شفاء،
  خاتم مبارك. Quest titles likewise, no final ".".
- Names of people and of non-descriptive places are transliterated by sound (STYLE_ar.md section 7:
  Formello فورميلو، Dharmon دارمون). Meaningful names are translated (Great Cave → الكهف العظيم،
  Tower of Magi → برج السحرة، Spider Lord → سيد العناكب). Creature types are translated (Giant Rat → جرذ عملاق).
- Fictional gods, rites and faiths follow STYLE_ar.md section 8 (never الله or Islamic ritual words).
- Do not give one Arabic word to two different English creatures or items (Ghoul غول ≠ Ogre أوغر).
- Do not use `"`, `\`, `_`, harakat, or any character outside STYLE_ar.md section 3.
- Same English word → same Arabic everywhere in the list (check your earlier entries).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && L10N_LANG=ar PYTHONUTF8=1 python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, characters not allowed, inconsistent name parts, untranslated).
"未訳" lines for parts other than yours are expected (the tool prints Japanese labels). Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → Arabic and why).
