# Scenario data strings (English → Simplified Chinese) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into Simplified Chinese (zh-CN).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_zh-hans.md` (especially sections 3, 5, 6, 7, 8, 9)
2. `REPO\trans_scen\jobs_zh-hans\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit in bytes; a Chinese character or full-width mark is 3 bytes, ASCII 1)

## By kind
| kind | on screen | Chinese |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary. **Small limits** (25 bytes = 8 characters) |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase ("小公园", "蜿蜒隧道") |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase ("任务告示板", "通往下水道的活板门") |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as Chinese shop names, notices formal, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase to shorten; never cut a word.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → “ ”. Never leave `_` or `"`.
- Shop names as Chinese shop names: Anastasia's Armor → 阿纳斯塔西娅护甲店, Efram's Forge → 埃弗拉姆铁匠铺,
  an inn → ……旅店, a pub → ……酒馆.
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately clumsy Chinese
  (wrong but similar-sounding characters: 我们要迟了你们).
- Directions: North 北, South 南, East 东, West 西 (北门, 南边). Stairs 楼梯, Ladder 梯子, Trapdoor 活板门, Sewers 下水道.

## Output and check
1. Write `REPO\trans_scen\zh-hans\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "译文", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=zh-hans PYTHONUTF8=1 python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
