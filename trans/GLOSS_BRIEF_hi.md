# Glossary job (English → Hindi) — Avernum: Escape From the Pit

Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_hi.md` — the Hindi style sheet. Sections 3, 5, 6, 7, 8, 9 and 10 apply to every term.
2. The input file you were given: `REPO\trans\gloss_in\<part>.json`, a list of
   `{"en": term, "cat": category, "max_bytes"?: limit, "example"?: English sentence using it}`.
3. If the job names a reference file (`REPO\trans\gloss_out_hi\core.json`), its translations are
   fixed: reuse them for every term that contains them (Fort Avernum → अवर्नम क़िला, so "Fort Avernum Gate" →
   "अवर्नम क़िले का फाटक").

## What to write
`REPO\trans\gloss_out_hi\<part>.json` (UTF-8, Write tool): a JSON list with one entry per input term, same order:
```json
[
{"en": "Fort Avernum", "hi": "अवर्नम क़िला", "keep": true, "g": "m"},
{"en": "Iron Sword", "hi": "लोहे की तलवार", "keep": true, "g": "f"},
{"en": "Healing Potion", "hi": "इलाज की दवा", "keep": true, "g": "f"},
{"en": "iron", "hi": "लोहा", "keep": false, "g": "m"}
]
```
- `hi`: the Hindi term in the direct case, singular (plural if the English is a plural name).
  Categories: `cr_name` creature name, `it_name` item name, `ab_name` ability,
  `ob_name`/`set_name` names of things/people, `shop` shop name, `quest` quest title,
  `term in text` a recurring name in the dialogue.
- `g`: grammatical gender of the Hindi noun (head of the phrase, the last noun): "m", "f", or "mpl"/"fpl" for
  plural names; for a person's name, the person's gender ("m"/"f") if known, else "".
- `keep`: true when every occurrence in the game text must use this exact translation (names of people,
  places, factions, monsters, items, spells, quests). false for ordinary words that should be translated
  freely in context (a common noun like "iron", "gate", "door").
- `max_bytes`: the hard limit in bytes (one byte per Devanagari code point: a vowel sign, a virama, a nukta and
  ं each count one; a space or ASCII 1). Stay within it: choose a shorter natural wording, never cut a word.
- Item names (`it_name`) are Hindi noun phrases, modifiers first: फ़ौलादी चौड़ी तलवार, इलाज की दवा,
  आशीर्वाद वाली अँगूठी. Quest titles likewise, no final । or ".".
- Names of people and of non-descriptive places are transliterated by sound (STYLE_hi.md section 7:
  Formello फ़ॉर्मेलो, Dharmon डार्मन). Meaningful names are translated (Great Cave → महागुफा,
  Tower of Magi → जादूगरों की मीनार, Spider Lord → मकड़ियों का सरदार). Creature types are translated
  (Giant Rat → विशाल चूहा) unless they are fantasy species named in STYLE_hi.md section 9 (Goblin गोबलिन, Ogre ओगर).
- Fictional gods, rites, faiths and social classes follow STYLE_hi.md section 8 (never भगवान / ईश्वर / प्रभु,
  real deity names, Hindu ritual words or caste words).
- Do not give one Hindi word to two different English creatures or items (Ghoul पिशाच ≠ Ghost भूत).
- Do not use `"`, `\`, `_`, Devanagari digits, or any character outside STYLE_hi.md section 3.
- Same English word → same Hindi everywhere in the list (check your earlier entries).

## Check
Run (Bash):
```
cd /l/project4/avernum-efp-l10n && L10N_LANG=hi PYTHONUTF8=1 python -I tools/merge_glossary.py trans
```
It merges all finished parts and prints problems (too long, characters not allowed, inconsistent name parts, untranslated).
"未訳" lines for parts other than yours are expected (the tool prints Japanese labels). Fix every problem that concerns your terms.

## Report
Briefly: number of terms, problems left, and up to 10 decisions you were unsure about (English → Hindi and why).
