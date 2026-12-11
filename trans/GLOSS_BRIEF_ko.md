# Glossary job (English → Korean) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ko.md` — the Korean style sheet. Sections 3, 5, 6, 7, 8 and 9 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_ko\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum → 아버넘 요새, so "Fort Avernum Gate" starts with 아버넘 요새).

## What to write
`REPO\trans\gloss_out_ko\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "ko": "아버넘 요새", "keep": true},
{"en": "iron", "ko": "철", "keep": false}
]
```
- `ko`: the Korean term. Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in bytes. A Hangul syllable is 2 bytes; ASCII letters, digits and spaces are 1.
  Stay within it: shorten by rephrasing (드레이크 군주 → 드레이크왕 only if needed), never by cutting a name in half.
- Item names (`it_name`) are noun phrases: 강철 브로드소드, 치유 물약, 축복받은 반지. Quest titles likewise, no final ".".
- Names of people and places: transliterate by the 외래어 표기법 from the English pronunciation
  (V→ㅂ, F→ㅍ, Z→ㅈ). Meaningful names are translated (Great Cave → 대동굴, Tower of Magi → 마법사의 탑).
- Only KS X 1001 syllables: avoid rare syllables (똠 햏 뷁 쌰 펲 샾 쬬 뢔 쎼 잌 숖). Do not use `"`, `\` or `_`.
- Same English word → same Korean everywhere in the list (check your earlier entries).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, not in EUC-KR, inconsistent name parts, untranslated).
"未訳" lines for parts other than yours are expected. Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → Korean and why).
