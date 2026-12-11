# Glossary job (English → Simplified Chinese) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_zh-hans.md` — the Simplified Chinese style sheet. Sections 3, 5, 6, 7, 8 and 9 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_zh-hans\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum → 阿弗纳姆堡, so "Fort Avernum Gate" → 阿弗纳姆堡大门).

## What to write
`REPO\trans\gloss_out_zh-hans\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "zh-hans": "阿弗纳姆堡", "keep": true},
{"en": "Iron Sword", "zh-hans": "铁剑", "keep": true},
{"en": "iron", "zh-hans": "铁", "keep": false}
]
```
- `zh-hans`: the Chinese term. Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in bytes. A Chinese character or full-width mark is 3 bytes; ASCII letters,
  digits and spaces are 1. Stay within it: choose a shorter natural wording, never cut a name in half.
- Item names (`it_name`) are Chinese noun phrases: 钢制阔剑, 治疗药水, 祝福戒指. Quest titles likewise, no final 。.
- Names of people and non-descriptive places: transliterate after the 新华社 tables from the English
  pronunciation (Aldous 奥尔德斯, Formello 福尔梅洛, Dharmon 达蒙). Use · between given name and surname.
  Meaningful names are translated (Great Cave → 大洞穴, Tower of Magi → 法师之塔, Spider Lord → 蜘蛛领主).
  Creature types are translated (Giant Rat → 巨鼠).
- Simplified characters only; no kana, no 「」. Do not use `"`, `\` or `_`.
- Same English word → same Chinese everywhere in the list (check your earlier entries and the core file).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && L10N_LANG=zh-hans PYTHONUTF8=1 python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, characters not allowed, inconsistent name parts, untranslated).
The tool prints Japanese labels; "未訳" (untranslated) lines for parts other than yours are expected.
Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → Chinese and why).
