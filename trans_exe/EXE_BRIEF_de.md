# Exe UI strings (English → German) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into German (de-DE).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_de.md` (especially sections 1, 3, 4, 5, 6, 8, 9)
2. `REPO\trans_exe\jobs_de\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in characters (one byte each; ä ö ü ß count one)

## Register by kind
| kind | use | German |
|---|---|---|
| message | message log at the bottom | short sentence in narration style, the party = ihr ("Ihr öffnet die Tür.", "Die Tür ist verschlossen."). A label such as "Get Items: ..." → "Gegenstände aufheben: ..." (colon + space) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 characters, short ("Gegenangriff!") |
| draw / label / button / tooltip | labels, buttons, tooltips | noun or infinitive, short (buttons especially): "Speichern", "Laden", "Abbrechen", "Fertig" |
| tutorial / help / long explanations | screens of explanation | address the player with **du** ("Klicke auf …", "Drücke …") |
| town | place names | follow the glossary |
| loading | loading screen | "Lade …" / "… wird geladen" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for German word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"%s gives %d gold."` → `"%1$s gibt %2$d Gold."`

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in German. Names come without article
(creature types like "Goblin" too): write sentences that work with a bare name in nominative or after a preposition.
- `[名前] + ' is wounded by spines.'` → `' wird von Stacheln verletzt.'`
- `[名前A] + ' overwhelms ' + [名前B] + ' with terror.'` → `' überwältigt '` + `' mit Schrecken.'`
- Avoid constructions that need the name in genitive or dative with an article; prefer "Ziel: [name]"-style
  only where nothing natural works.
- Keep the English leading/trailing spaces of a piece unless the German needs a different join (then make the
  joined result have exactly one space between words).
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- coins / gold → Gold (no plural).

## UI terms (same as the script translation)
Difficulty: Entspannt / Normal / Schwer / Qual. Dual Wield (equipment label): Beidhändig. Dual Wielding (skill): Beidhändiger Kampf.
spell energy: Zauberenergie (short: ZE). health: Gesundheit. action points: Aktionspunkte (AP). experience: Erfahrung. level: Stufe.
Mage Spell: Magierzauber. Priest Spell: Priestergebet. Cast Mage Spell: Magierzauber wirken. Cast Priest Spell: Priestergebet sprechen.
Encumbrance: Belastung. Fatigue: Erschöpfung. Inventory: Inventar. Junk Bag: Krimskrams-Beutel. Quick Use Items: Schnellzugriff.
Character Editor: Charaktereditor. Statistics: Werte. Trait: Eigenschaft. Skills: Fertigkeiten. Settings: Einstellungen.
Save / Load: Speichern / Laden. Quest: Aufgabe. Journal: Tagebuch. Bestiary: Bestiarium. Default Attack: Standardangriff.
Hit points shown as numbers: Gesundheit; "HP" in tight labels → "LP".

## Hotkeys
If the English shows a key letter in a label ("(S)ave", "[L]oad"), choose a letter that occurs in the German word,
keep each letter unique within one screen, and do not use Y/Z for anything the player must find by keyboard position.

## Output and check
1. Write `REPO\trans_exe\de\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "Übersetzung", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON. Never use `"` inside a translation; speech in „ “.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=de PYTHONUTF8=1 python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
