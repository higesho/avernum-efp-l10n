# Scenario data strings (English → Arabic) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into Arabic (Modern Standard Arabic).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ar.md` (especially sections 3, 5, 6, 7, 8, 9, 10)
2. `REPO\trans_scen\jobs_ar\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit in bytes: an Arabic letter is 2 bytes, ASCII 1)

## By kind
| kind | on screen | Arabic |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary. **Small limits** |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase ("حديقة صغيرة", "نفق متعرج") |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase ("لوحة الأعمال", "باب المجارير") |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as Arabic shop names, notices formal, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase to shorten; never cut a word.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → «» (no spaces inside). Never leave `_` or `"`.
- Shop names as Arabic shop names: Anastasia's Armor → دروع أناستاسيا، Efram's Forge → مصهر إفرام.
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately misspelled Arabic (wrong hamza, ه for ة, missing letters).
- Directions: North الشمال, South الجنوب, East الشرق, West الغرب (البوابة الشمالية، النفق الغربي). Stairs درج،
  Ladder سلّم، Trapdoor باب أرضي، Sewers المجارير.
- Arabic punctuation ، ؛ ؟, no space before punctuation.

## Output and check
1. Write `REPO\trans_scen\ar\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "الترجمة", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=ar PYTHONUTF8=1 python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
