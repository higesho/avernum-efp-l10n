# Exe UI strings (English → French) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into French (fr-FR).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_fr.md` (especially sections 1, 3, 4, 5, 6, 8, 9)
2. `REPO\trans_exe\jobs_fr\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in characters (one byte each; é à ç œ count one)

## Register by kind
| kind | use | French |
|---|---|---|
| message | message log at the bottom | short sentence in narration style, the party = vous ("Vous ouvrez la porte.", "La porte est verrouillée."). A label such as "Get Items: ..." → "Ramasser des objets : ..." (space, colon, space) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 characters, short ("Riposte !") |
| draw / label / button / tooltip | labels, buttons, tooltips | noun or infinitive, short (buttons especially): "Sauvegarder", "Charger", "Annuler", "Terminé" |
| tutorial / help / long explanations | screens of explanation | address the player with **vous** ("Cliquez sur …", "Appuyez sur …") |
| town | place names | follow the glossary |
| loading | loading screen | "Chargement…" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for French word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"Gold: %d (%s)"` → `"Or : %2$d (%1$s)"` only when the order must change; otherwise keep plain `%s %d`

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in French. Names come without article
(creature types like "Gobelin" too) and may be male or female: write sentences that work with a bare name as subject
or after a preposition, and avoid adjectives or participles that agree with the name (STYLE_fr.md section 4).
- `[名前] + ' is wounded by spines.'` → `' se blesse sur des épines.'`
- `[名前A] + ' overwhelms ' + [名前B] + ' with terror.'` → `' terrifie '` + `'.'`
- Before a name starting with a vowel French would elide (de Erika → d’Erika); the code cannot: prefer constructions
  without de/le before the name; use "Cible : [name]"-style only where nothing natural works.
- Keep the English leading/trailing spaces of a piece unless the French needs a different join (then make the
  joined result have exactly one space between words).
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- coins / gold → pièces d’or / or.

## UI terms (same as the script translation)
Difficulty: Détente / Normal / Difficile / Supplice. Dual Wield (equipment label): Deux armes. Dual Wielding (skill): Combat à deux armes.
spell energy: Énergie magique (short: EM). health: Santé. action points: points d’action (PA). experience: Expérience. level: Niveau (short: Niv.).
Mage Spell: Sort de mage. Priest Spell: Sort de prêtre. Cast Mage Spell: Lancer un sort de mage. Cast Priest Spell: Lancer un sort de prêtre.
Encumbrance: Encombrement. Fatigue: Fatigue. Inventory: Inventaire. Junk Bag: Sac de bric-à-brac. Quick Use Items: Accès rapide.
Character Editor: Éditeur de personnage. Statistics: Caractéristiques. Trait: Trait. Skills: Compétences. Settings: Paramètres.
Save / Load: Sauvegarder / Charger. Quest: Quête. Journal: Journal. Bestiary: Bestiaire. Default Attack: Attaque par défaut.
Hit points shown as numbers: Santé; "HP" in tight labels → "PV".

## Hotkeys
If the English shows a key letter in a label ("(S)ave", "[L]oad"), choose a letter that occurs in the French word and
keep each letter unique within one screen.

## Output and check
1. Write `REPO\trans_exe\fr\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "Traduction", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON. Never use `"` inside a translation; speech in « » with spaces inside. A space before ! ? ; :.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=fr PYTHONUTF8=1 python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
