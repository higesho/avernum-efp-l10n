# Translator brief (English → Hindi) — Avernum: Escape From the Pit scripts

You translate the script text of the PC RPG "Avernum: Escape From the Pit" into Hindi (standard Hindi, Devanagari).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_hi.md` — the style sheet. **Follow all of it.**
2. `REPO\trans\jobs_hi\<job>.json` — your job:
   - `chunks`: chunk names to translate, in this order
   - `glossary`: English → Hindi. **Terms here must be translated exactly so**, inflected as Hindi needs
     (oblique and plural: क़िला → क़िले में, गोबलिन → गोबलिनों को).
   - `voices`: speakers whose voice is already decided. **Keep their gender, how they address the party
     (आप / तुम / तू), how the party addresses them (आप / तुम, titles), their tone and manner.**
   - `known`: English strings already translated elsewhere. **A unit whose English is identical uses that translation as it is.**

## Each chunk
1. Read `REPO\trans\chunks\<chunk>.json`. Each element of `units`:
   - `id` (the output key), `kind` (see STYLE_hi.md section 1), `en` (English)
   - `ctx` (optional): the script comment before it, often the speaker's name
   - `code` (optional): the script line using it; the string is a piece joined with other values
   - `max` (optional): limit in characters
   The units are in the order of the conversation. Read the surrounding units before translating.
2. Translate every unit and write `REPO\trans\hi\<chunk>.json` (UTF-8 JSON, Write tool):
   ```json
   {
   "12": "अनुवाद",
   "13": "अनुवाद",
   "_voices": {"Andrew": "male; आप to the party; kind, flustered. Party → him: आप, no title"}
   }
   ```
   - Keys are the ids as strings. Include every id of the chunk.
   - `_voices`: for every speaker in this chunk: name (English name if different), **gender** (from the English
     he/she, titles, names; "unknown" if nothing says), how they address the party (आप / तुम / तू), tone (formal,
     curt, rough, haughty...), personality, and how the party addresses them (आप / तुम, title).
   - Never use `"` or `\` inside a translation. Speech goes in “ ”. Sentences end with । (never "."), no space
     before punctuation. Western digits.
   - Religion and caste: the game's gods and rites are fictional: never भगवान / ईश्वर / प्रभु, real deity names,
     Hindu ritual words or caste words (STYLE_hi.md section 8). Faithful otherwise: nothing is cut or softened.
3. Check (Bash):
   ```
   cd /l/project4/avernum-efp-l10n && L10N_LANG=hi PYTHONUTF8=1 python -I tools/check_trans.py trans <chunk>
   ```
   (some checker messages are in Japanese; the meaning is clear from the id and the quoted text)
   - `E` (error): fix that id and rewrite the file until there are no errors.
   - `W` "対訳表の… が使われていない" (glossary term not used): use the glossary translation unless the
     context makes it impossible.
   - `W` "英語のまま" (left in English): translate it unless it must stay (names only, credits, passwords).
   - `W` "単位を換算している": you converted feet/miles to metric; keep फ़ुट / मील.
4. Next chunk. Later chunks of the same file keep the voices and terms you chose.

## When done
Report briefly:
- chunks done, errors and warnings left
- proper nouns not in the glossary that you decided (English → Hindi)
- up to 5 places where you were unsure
