# Scenario data strings (English → Hindi) — Avernum: Escape From the Pit

You translate the strings in the town and outdoor data (AScenData.dat) into Hindi (standard Hindi, Devanagari).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_hi.md` (especially sections 3, 5, 6, 7, 8, 9, 10)
2. `REPO\trans_scen\jobs_hi\<job>.json` — `glossary` (**terms here must be used exactly**)
3. `REPO\trans_scen\chunks\<job>.json` — the strings: `id`, `kind`, `en`, `max_bytes` (limit in bytes: one byte per
   Devanagari code point, ASCII 1)

## By kind
| kind | on screen | Hindi |
|---|---|---|
| town name / outdoor name | names of towns and outdoor sections ("Entering: ~", the map) | place name per glossary. **Small limits** |
| town area / outdoor area | the place name shown on entering ("Small Park", "Winding Tunnel") | short noun phrase ("छोटा बाग़", "घुमावदार सुरंग") |
| town label / outdoor label | labels on the map ("Job Board", "Trapdoor to Sewers") | short noun phrase ("काम का बोर्ड", "नालों का चोर-दरवाज़ा") |
| town sign / outdoor sign | text of signs, notices, wall writing | sign-like: shop names as Hindi shop names, notices formal, graffiti in the original's tone |

- **Respect `max_bytes`.** Rephrase to shorten; never cut a word.
- `|` is a line break: same number, same relative positions (`||` is an empty line).
- `_` speech → “ ”. Never leave `_` or `"`.
- Shop names as Hindi shop names: Anastasia's Armor → अनास्तासिया के कवच, Efram's Forge → एफ़्रम की भट्ठी.
- Misspelled graffiti by goblins or ogres ("we will eet you if we donut like yu") → deliberately misspelled Hindi
  (wrong vowel signs, missing nukta, wrong nasal).
- Directions: North उत्तर, South दक्षिण, East पूर्व, West पश्चिम (उत्तरी फाटक, पश्चिमी सुरंग). Stairs सीढ़ियाँ,
  Ladder सीढ़ी, Trapdoor चोर-दरवाज़ा, Sewers नाले.
- Sentences end with ।, no space before punctuation, Western digits. Religion and caste rules: STYLE_hi.md section 8.

## Output and check
1. Write `REPO\trans_scen\hi\<job>.json` (UTF-8 JSON, Write tool): `{"name0001": "अनुवाद", ...}` with every id.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=hi PYTHONUTF8=1 python -I tools/scen_tool.py check trans_scen <job>`
   (messages are in Japanese). Fix until no errors (E); fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
