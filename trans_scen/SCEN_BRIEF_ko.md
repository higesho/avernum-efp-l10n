# Scenario data strings (English → Korean) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into Korean.
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ko.md` (especially sections 3, 5, 7, 8, 9)
2. `REPO\trans_scen\jobs\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit; Hangul syllable 2 bytes, ASCII 1)

## By kind
| kind | on screen | Korean |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary (Fort Avernum → 아버넘 요새). **Small limits** |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as noun phrases, notices in 합니다체, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase to shorten.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → “ ”. Never leave `_`.
- Shop names as Korean shop names: Anastasia's Armor → 아나스타샤 방어구점, Efram's Forge → 에프람 대장간.
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately broken, misspelled Korean.
- Directions: North 북쪽, South 남쪽, East 동쪽, West 서쪽. Stairs/Stairway 계단, Ladder 사다리, Trapdoor 뚜껑문, Sewers 하수도.

## Output and check
1. Write `REPO\trans_scen\ko\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "번역", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
