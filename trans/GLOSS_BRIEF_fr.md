# Glossary job (English → French) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_fr.md` — the French style sheet. Sections 3, 5, 6, 7, 8 and 9 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_fr\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum stays Fort Avernum, so "Fort Avernum Gate" → "Porte de Fort Avernum").

## What to write
`REPO\trans\gloss_out_fr\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "fr": "Fort Avernum", "keep": true, "g": "m"},
{"en": "Iron Sword", "fr": "Épée de fer", "keep": true, "g": "f"},
{"en": "iron", "fr": "fer", "keep": false, "g": "m"}
]
```
- `fr`: the French term, singular (plural if the English is a plural name), without article
  (Grande Caverne, not la Grande Caverne), capitalized as STYLE_fr.md section 6 says.
  Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `g`: grammatical gender of the French noun (head of the phrase): "m", "f", or "mpl"/"fpl" for plural-only names;
  "" for names of people that take no article and for non-nouns.
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in characters (one byte each; é à ç œ count one). Stay within it:
  choose a shorter natural wording, never cut a word in half.
- Item names (`it_name`) are noun phrases in French word order and capitalization: Épée large en acier,
  Potion de soin, Anneau béni. Quest titles likewise, no final ".".
- Names of people and of non-descriptive places stay as in the English (Aldous, Formello, Dharmon).
  Meaningful names are translated (Great Cave → Grande Caverne, Tower of Magi → Tour des Mages,
  Spider Lord → Seigneur araignée). Creature types are translated (Giant Rat → Rat géant).
- Do not use `"`, `\`, `_` or any character outside STYLE_fr.md section 3.
- Same English word → same French everywhere in the list (check your earlier entries).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && L10N_LANG=fr PYTHONUTF8=1 python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, characters not allowed, inconsistent name parts, untranslated).
"未訳" lines for parts other than yours are expected (the tool prints Japanese labels). Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → French and why).
