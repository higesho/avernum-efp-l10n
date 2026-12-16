# Exe UI strings (English → Hindi) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into Hindi (standard Hindi, Devanagari).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_hi.md` (especially sections 1, 3, 4, 5, 6, 8, 9, 10)
2. `REPO\trans_exe\jobs_hi\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in bytes (one byte per Devanagari code point, ASCII 1)

## Register by kind
| kind | use | Hindi |
|---|---|---|
| message | message log at the bottom | short narration sentence, the party = आप ("आप दरवाज़ा खोलते हैं।", "दरवाज़ा बंद है।"). A label such as "Get Items: ..." → "सामान उठाएँ: ..." (colon, space) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 bytes, short ("पलटवार!") |
| draw / label / button / tooltip | labels, buttons, tooltips | noun or polite imperative, short (buttons especially): "सहेजें", "लोड करें", "रद्द करें", "ठीक है" |
| tutorial / help / long explanations | screens of explanation | address the player with आप and the polite imperative ("… पर क्लिक करें", "… दबाएँ") |
| town | place names | follow the glossary |
| loading | loading screen | "लोड हो रहा है…" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for Hindi word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"%s attacks %s"` → `"%1$s ने %2$s पर हमला किया।"` keeps the order;
  reorder only when Hindi needs it.

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in Hindi. Names (people or creature types like "गोबलिन") may be
male or female: avoid gendered verbs after a name (STYLE_hi.md section 4): use ने + transitive perfective
("[name] ने हमला किया"), को constructions ("[name] को चोट लगती है"), or the present tense plural-free forms;
masculine singular only as a last resort.
- `[名前] + ' is wounded by spines.'` → `' को काँटों से चोट लगती है।'`
- `[名前A] + ' overwhelms ' + [名前B] + ' with terror.'` → `' ने '` + `' को आतंकित कर दिया।'`
- Postpositions (को, से, पर, में, का/की/के) are separate words: they can stand at the start of a piece.
  का/की/के agree with the possessed noun that follows.
- Keep the English leading/trailing spaces of a piece unless Hindi needs a different join (then make the
  joined result have exactly one space between words).
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- coins / gold → सोने के सिक्के / सोना.

## UI terms (same as the script translation)
Difficulty: आरामदेह / सामान्य / कठिन / यातना. Dual Wield (equipment label): दो हथियार. Dual Wielding (skill): दो हथियारों से लड़ना.
spell energy: जादुई ऊर्जा (short: ऊर्जा). health: स्वास्थ्य. action points: चाल अंक. experience: अनुभव. level: लेवल.
Mage Spell: जादूगरी मंत्र. Priest Spell: पुजारी मंत्र. Cast Mage Spell: जादूगरी मंत्र चलाएँ. Cast Priest Spell: पुजारी मंत्र चलाएँ.
Encumbrance: बोझ. Fatigue: थकान. Inventory: सामान. Junk Bag: कबाड़ का थैला. Quick Use Items: फ़ौरी इस्तेमाल.
Character Editor: पात्र संपादक. Statistics: गुणांक. Trait: गुण. Skills: कौशल. Settings: सेटिंग्स.
Save / Load: सहेजें / लोड करें. Quest: मिशन. Journal: डायरी. Bestiary: जीव-कोश. Default Attack: सामान्य हमला.
Hit points shown as numbers: स्वास्थ्य.

## Hotkeys
Keys stay Latin. If the English shows a key letter in a label ("(S)ave", "[L]oad"), keep the Latin key in brackets
before the Hindi word ("[S] सहेजें") and keep each key unique within one screen. No underlines.

## Output and check
1. Write `REPO\trans_exe\hi\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "अनुवाद", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON. Never use `"` inside a translation; speech in “ ”. Sentences end with ।,
   no space before punctuation, Western digits.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=hi PYTHONUTF8=1 python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
