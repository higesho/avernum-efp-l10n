# Scenario data strings (English → German) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into German (de-DE).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_de.md` (especially sections 3, 5, 6, 7, 8, 9)
2. `REPO\trans_scen\jobs_de\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit in characters; ä ö ü ß count one)

## By kind
| kind | on screen | German |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary. **Small limits** |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase ("Kleiner Park", "Gewundener Tunnel") |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase ("Auftragstafel", "Falltür zur Kanalisation") |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as German shop names, notices formal, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase or use a compound to shorten; never cut a word.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → „ “. Never leave `_` or `"`.
- Shop names as German shop names: Anastasia's Armor → Anastasias Rüstungen, Efram's Forge → Eframs Schmiede
  (genitive -s without apostrophe; names ending in s/x/z take ').
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately misspelled German.
- Directions: North Norden, South Süden, East Osten, West Westen (Nord-/Süd- in compounds). Stairs Treppe,
  Ladder Leiter, Trapdoor Falltür, Sewers Kanalisation.

## Output and check
1. Write `REPO\trans_scen\de\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "Übersetzung", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=de PYTHONUTF8=1 python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
