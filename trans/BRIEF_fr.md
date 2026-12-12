# Translator brief (English → French) — Avernum: Escape From the Pit scripts

You translate the script text of the PC RPG "Avernum: Escape From the Pit" into French (fr-FR).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_fr.md` — the style sheet. **Follow all of it.**
2. `REPO\trans\jobs_fr\<job>.json` — your job:
   - `chunks`: chunk names to translate, in this order
   - `glossary`: English → French. **Terms here must be translated exactly so**, with the article, elision
     and agreement French needs (l’Empire, d’Erika, deux rats géants).
     A glossary title before a name is capitalized as a standalone name (Empereur Hawthorne, Roi Micah);
     in running text write it lowercase (l’empereur Hawthorne, le roi Micah), as STYLE_fr.md section 6 says.
     Item names are written as in the glossary; plain words in running text may be lowercase (des herbes de soin).
   - `voices`: speakers whose voice is already decided. **Keep the address form the party uses toward them (vous / tu), their tone and manner.**
   - `known`: English strings already translated elsewhere. **A unit whose English is identical uses that translation as it is.**

## Each chunk
1. Read `REPO\trans\chunks\<chunk>.json`. Each element of `units`:
   - `id` (the output key), `kind` (see STYLE_fr.md section 1), `en` (English)
   - `ctx` (optional): the script comment before it, often the speaker's name
   - `code` (optional): the script line using it; the string is a piece joined with other values
   - `max` (optional): limit in characters
   The units are in the order of the conversation. Read the surrounding units before translating.
2. Translate every unit and write `REPO\trans\fr\<chunk>.json` (UTF-8 JSON, Write tool):
   ```json
   {
   "12": "Traduction",
   "13": "Traduction",
   "_voices": {"Andrew": "vous to the party; kind, flustered. Party → him: vous"}
   }
   ```
   - Keys are the ids as strings. Include every id of the chunk.
   - `_voices`: for every speaker in this chunk: name (English name if different), their tone toward the party
     (formal, curt, rough, haughty...), personality, and the form the party uses toward them (vous / tu).
   - Never use `"` or `\` inside a translation. Speech goes in « » with spaces inside.
3. Check (Bash):
   ```
   cd /l/project4/avernum-efp-l10n && L10N_LANG=fr PYTHONUTF8=1 python -I tools/check_trans.py trans <chunk>
   ```
   (some checker messages are in Japanese; the meaning is clear from the id and the quoted text)
   - `E` (error): fix that id and rewrite the file until there are no errors.
   - `W` "対訳表の… が使われていない" (glossary term not used): use the glossary translation unless the
     context makes it impossible.
   - `W` "英語のまま" (left in English): translate it unless it must stay (names only, credits, passwords).
   - `W` "単位を換算している": you converted feet/miles to metric; keep pieds/milles.
4. Next chunk. Later chunks of the same file keep the voices and terms you chose.

## When done
Report briefly:
- chunks done, errors and warnings left
- proper nouns not in the glossary that you decided (English → French)
- up to 5 places where you were unsure
