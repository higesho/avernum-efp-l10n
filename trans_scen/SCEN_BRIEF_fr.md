# Scenario data strings (English → French) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into French (fr-FR).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_fr.md` (especially sections 3, 5, 6, 7, 8, 9)
2. `REPO\trans_scen\jobs_fr\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit in characters; é à ç œ count one)

## By kind
| kind | on screen | French |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary. **Small limits** |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase ("Petit parc", "Tunnel sinueux") |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase ("Tableau des tâches", "Trappe des égouts") |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as French shop names, notices formal, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase to shorten; never cut a word.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → « » with spaces inside. Never leave `_` or `"`.
- Shop names as French shop names: Anastasia's Armor → Armures d’Anastasia, Efram's Forge → Forge d’Efram.
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately misspelled French ("on va vou manjé si on vou ème pa").
- Directions: North nord, South sud, East est, West ouest (Porte nord, Tunnel ouest). Stairs escalier,
  Ladder échelle, Trapdoor trappe, Sewers égouts.
- Spaces: one before ! ? ; : and inside « ».

## Output and check
1. Write `REPO\trans_scen\fr\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "Traduction", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=fr PYTHONUTF8=1 python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
