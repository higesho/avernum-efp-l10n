# Translator brief (English → Simplified Chinese) — Avernum: Escape From the Pit scripts

You translate the script text of the PC RPG "Avernum: Escape From the Pit" into Simplified Chinese (zh-CN).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_zh-hans.md` — the style sheet. **Follow all of it.**
2. `REPO\trans\jobs_zh-hans\<job>.json` — your job:
   - `chunks`: chunk names to translate, in this order
   - `glossary`: English → Chinese. **Terms here must be translated exactly so.**
   - `voices`: speakers whose voice is already decided. **Keep their address (您 / 你 / 你们 / 各位) and manner.**
   - `known`: English strings already translated elsewhere. **A unit whose English is identical uses that translation as it is.**

## Each chunk
1. Read `REPO\trans\chunks\<chunk>.json`. Each element of `units`:
   - `id` (the output key), `kind` (see STYLE_zh-hans.md section 1), `en` (English)
   - `ctx` (optional): the script comment before it, often the speaker's name
   - `code` (optional): the script line using it; the string is a piece joined with other values
   - `max` (optional): limit in characters
   The units are in the order of the conversation. Read the surrounding units before translating.
2. Translate every unit and write `REPO\trans\zh-hans\<chunk>.json` (UTF-8 JSON, Write tool):
   ```json
   {
   "12": "译文",
   "13": "译文",
   "_voices": {"Andrew": "polite, 各位 to the party; kind, flustered. Party → him: 您"}
   }
   ```
   - Keys are the ids as strings. Include every id of the chunk.
   - `_voices`: for every speaker in this chunk: name (English name), their address toward the party
     (各位/您, 你们/你, haughty), personality, and the address the party uses toward them.
   - Never use `"` or `\` inside a translation. Speech goes in “ ”.
3. Check (Bash):
   ```
   cd /l/project4/avernum-efp-l10n && L10N_LANG=zh-hans PYTHONUTF8=1 python -I tools/check_trans.py trans <chunk>
   ```
   (some checker messages are in Japanese; the meaning is clear from the id and the quoted text)
   - `E` (error): fix that id and rewrite the file until there are no errors.
   - `W` "対訳表の… が使われていない" (glossary term not used): use the glossary translation unless the
     context makes it impossible.
   - `W` "英語のまま" (left in English): translate it unless it must stay (credits, passwords such as ‘Kro’).
   - `W` "単位を換算している": you converted feet/miles to metric; keep 英尺/英里.
4. Next chunk. Later chunks of the same file keep the voices and terms you chose.

## When done
Report briefly:
- chunks done, errors and warnings left
- proper nouns not in the glossary that you decided (English → Chinese)
- up to 5 places where you were unsure
