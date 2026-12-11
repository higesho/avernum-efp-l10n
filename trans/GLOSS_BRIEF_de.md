# Glossary job (English → German) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_de.md` — the German style sheet. Sections 3, 5, 6, 7, 8 and 9 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_de\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum stays Fort Avernum, so "Fort Avernum Gate" → "Tor von Fort Avernum").

## What to write
`REPO\trans\gloss_out_de\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "de": "Fort Avernum", "keep": true, "g": "n"},
{"en": "Iron Sword", "de": "Eisenschwert", "keep": true, "g": "n"},
{"en": "iron", "de": "Eisen", "keep": false, "g": "n"}
]
```
- `de`: the German term, in the nominative singular (plural if the English is a plural name).
  Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `g`: grammatical gender of the German noun (head of the phrase): "m", "f", "n", or "pl" for plural-only names;
  "" for names of people that take no article and for non-nouns.
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in characters (one byte each; ä ö ü ß count one). Stay within it:
  choose a shorter natural wording or a compound, never cut a word in half.
- Item names (`it_name`) are noun phrases in German word order and capitalization: Stahlbreitschwert,
  Heiltrank, Gesegneter Ring. Quest titles likewise, no final ".".
- Names of people and of non-descriptive places stay as in the English (Aldous, Formello, Dharmon).
  Meaningful names are translated (Great Cave → Große Höhle, Tower of Magi → Turm der Magier,
  Spider Lord → Spinnenfürst). Creature types are translated (Giant Rat → Riesenratte).
- Do not use `"`, `\`, `_`, ẞ or any character outside STYLE_de.md section 3.
- Same English word → same German everywhere in the list (check your earlier entries).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && L10N_LANG=de PYTHONUTF8=1 python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, characters not allowed, inconsistent name parts, untranslated).
"未訳" lines for parts other than yours are expected (the tool prints Japanese labels). Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → German and why).
