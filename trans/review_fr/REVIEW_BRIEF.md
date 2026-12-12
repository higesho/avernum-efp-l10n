# French bilingual review — Avernum: Escape From the Pit

You review an existing English→French translation (fr-FR) for **errors**, not taste. You are a native-level French editor. When unsure, do not submit a change.

Read first: `L:\project4\avernum-efp-l10n\trans\STYLE_fr.md` (the authority on register, typography, names).

## Input
Your job file `L:\project4\avernum-efp-l10n\work\review_fr\jobs\rNN.md`:
- a character sheet (how each speaker addresses the party / how the party addresses them),
- the glossary for terms in this job,
- units: `@key [kind] {speaker}` with EN and FR lines, sometimes `Note:` lines from a mechanical lint (check each note, fix only real errors). `(xN)` means the same pair occurs N times; one fix covers all.

Unit kinds: `question` = the party's dialogue choice; `text`/`lib` = NPC speech in « … » and narration around it; `print_str`/`message_dialog` = messages; `give_char_text_bubble` = short speech bubbles (no quotes); `print_named_str` = name + message joined at runtime (the name comes first, the text must not agree with an unknown gender/number).

## How to read
Read the file in pieces of about 250 lines, to the end, without skimming. For each unit map every EN clause, subject, object, negation, number and name to the FR.

## Errors to catch
- Meaning errors: polysemy and syntax misreadings, subject/object swaps, negation/wish/certainty confused (must not vs need not), literal idioms, misread onomatopoeia, false friends (actually ≠ actuellement, eventually ≠ éventuellement, library ≠ librairie…).
- Omitted or added sentences / clauses.
- Speaker errors: party lines translated as NPC lines or the reverse; wrong person.
- Register against the sheet and STYLE_fr.md:
  - Narration, help and tutorial text address the party/player with **vous** (masculine plural agreement: vous êtes épuisés).
  - NPCs always address the party with **vous**. Party → NPC follows the sheet (vous by default, tu where the sheet says tu). When fixing register, fix every pronoun, verb form, imperative and possessive in the line.
  - The party always speaks as **nous** (never je), even when the English says I/me.
- Terms: glossary terms must be used (inflected, with articles and elision as needed). Do not force a glossary term onto a homograph (Ward the rank = prévôt; a magical ward = égide; Pit as a hole = fosse, not the title).
- Grammar and spelling: agreement (glossary gender), past participle agreement, conjugation, subjunctive after que where required, elision (le/la → l’, de → d’, que → qu’), missing accents (also on capitals: À, É), typos.
- Typography: speech in « … » with spaces inside; inner quotes “ … ”; a space before ! ? ; : and none before , or .; apostrophe ’. Keep leading/trailing spaces exactly as in EN (fragments are joined at runtime).

## Do not
- Do not reword correct lines for style. Do not change names. Do not translate names left in English on purpose ("Name", personal names).
- Do not change the game title "Avernum: Escape From the Pit".
- Do not change « Kro » « Bas » « Eng » « Kai » (or “Kro” etc. inside speech), or keywords the player must type.

## Output
Write `L:\project4\avernum-efp-l10n\work\review_fr\out\rNN.json` (UTF-8) with the Write tool: a JSON array of fixed units only:
```json
[{"key": "t5Cotradlg__04#187", "type": "meaning", "why": "short reason in English", "fr": "full corrected French text of the unit"}]
```
`type` is one of: meaning, omission, addition, register, speaker, term, grammar, fragment.
`fr` is the complete new text of the unit (same leading/trailing spaces as the old FR). Write `[]` if nothing needs fixing.
Validate your file: `python -I -X utf8 -c "import json;print(len(json.load(open(r'L:\project4\avernum-efp-l10n\work\review_fr\out\rNN.json',encoding='utf-8'))))"`

Final reply (short): number of fixes, count per type, and the keys of the 3 most serious fixes.
