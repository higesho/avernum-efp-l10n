# Translator brief (English → Korean) — Avernum: Escape From the Pit scripts

You translate the script text of the PC RPG "Avernum: Escape From the Pit" into Korean.
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ko.md` — the style sheet. **Follow all of it.**
2. `REPO\trans\jobs\<job>.json` — your job:
   - `chunks`: chunk names to translate, in this order
   - `glossary`: English → Korean. **Terms here must be translated exactly so**, also lower-case,
     plural and possessive forms (bandits → 산적, graymold → 회색 곰팡이).
   - `voices`: speakers whose voice is already decided. **Keep their register and manner.**
   - `known`: English strings already translated elsewhere. **A unit whose English is identical uses that translation as it is.**

## Each chunk
1. Read `REPO\trans\chunks\<chunk>.json`. Each element of `units`:
   - `id` (the output key), `kind` (see STYLE_ko.md section 1), `en` (English)
   - `ctx` (optional): the script comment before it, often the speaker's name
   - `code` (optional): the script line using it; the string is a piece joined with other values
   - `max` (optional): limit in characters
   The units are in the order of the conversation. Read the surrounding units before translating.
2. Translate every unit and write `REPO\trans\ko\<chunk>.json` (UTF-8 JSON, Write tool):
   ```json
   {
   "12": "번역문",
   "13": "번역문",
   "_voices": {"앤드루 (Andrew)": "해요체 to the party; kind, flustered. Party → him: 해요체"}
   }
   ```
   - Keys are the ids as strings. Include every id of the chunk.
   - `_voices`: for every speaker in this chunk: Korean name (English name), their register toward
     the party, personality, and the register the party uses toward them.
   - Never use `"` or `\` inside a translation.
3. Check (Bash):
   ```
   cd /l/project4/avernum-efp-l10n && python -I tools/check_trans.py trans <chunk>
   ```
   (the checker prints its messages in Japanese; the meaning is clear from the id and the quoted text)
   - `E` (error): fix that id and rewrite the file until there are no errors.
   - `W` "対訳表の… が使われていない" (glossary term not used): use the glossary translation unless the
     context makes it impossible.
   - `W` "英語のまま" (left in English): translate it unless it must stay (credits, passwords in Latin letters).
4. Next chunk. Later chunks of the same file keep the voices and terms you chose.

## Particles after run-time values
`print_named_str` units are shown after a creature's or person's name: start them with a marker
(`{은/는}`, `{이/가}`, `{을/를}`, `{과/와}`, `{으로/로}`, `{}` for no particle). The game picks the
right form. Details: STYLE_ko.md section 4.

## When done
Report briefly:
- chunks done, errors and warnings left
- proper nouns not in the glossary that you decided (English → Korean)
- up to 5 places where you were unsure
