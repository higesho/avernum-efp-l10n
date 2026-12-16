# Exe UI strings (English → Arabic) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into Arabic (Modern Standard Arabic).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ar.md` (especially sections 1, 3, 4, 5, 6, 8, 9, 10)
2. `REPO\trans_exe\jobs_ar\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in bytes (an Arabic letter is 2 bytes, ASCII 1)

## Register by kind
| kind | use | Arabic |
|---|---|---|
| message | message log at the bottom | short sentence in narration style, the party = أنتم ("تفتحون الباب.", "الباب مقفل."). A label such as "Get Items: ..." → "التقاط الأغراض: ..." (colon, space) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 bytes, short ("ردّ الضربة!") |
| draw / label / button / tooltip | labels, buttons, tooltips | noun or verbal noun, short (buttons especially): "حفظ", "تحميل", "إلغاء", "تم" |
| tutorial / help / long explanations | screens of explanation | address the player with the masculine singular imperative ("انقر على …", "اضغط …") |
| town | place names | follow the glossary |
| loading | loading screen | "جارٍ التحميل…" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for Arabic word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"%s attacks %s"` → `"%2$s يهاجمه %1$s"` only when the order must change; otherwise keep plain `%s %d`.
- Write the specifiers in logical order like any other text; the game draws them in place (a number or a Latin name stays left to right).

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in Arabic. Names come without ال
(creature types like "غوبلن" too) and may be male or female: write the name as the subject of a nominal sentence
with a masculine singular predicate (STYLE_ar.md section 4).
- `[名前] + ' is wounded by spines.'` → `' يُجرح بالأشواك.'`
- `[名前A] + ' overwhelms ' + [名前B] + ' with terror.'` → `' يرعب '` + `'.'`
- A preposition before a name is a separate word only where Arabic writes it so (في، على، إلى، من، عن);
  ب ل ك و cannot be joined to a name from another piece: rephrase (مع، إلى، لصالح) or use a label form ("الهدف: [name]").
- Keep the English leading/trailing spaces of a piece unless the Arabic needs a different join (then make the
  joined result have exactly one space between words).
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- coins / gold → قطع ذهبية / ذهب.

## UI terms (same as the script translation)
Difficulty: استرخاء / عادي / صعب / عذاب. Dual Wield (equipment label): سلاحان. Dual Wielding (skill): القتال بسلاحين.
spell energy: الطاقة السحرية (short: طاقة). health: الصحة. action points: نقاط الحركة. experience: الخبرة. level: المستوى.
Mage Spell: تعويذة سحر. Priest Spell: تعويذة كهنوت. Cast Mage Spell: إلقاء تعويذة سحر. Cast Priest Spell: إلقاء تعويذة كهنوت.
Encumbrance: الحمولة. Fatigue: الإرهاق. Inventory: الحقيبة. Junk Bag: كيس المهملات. Quick Use Items: الاستخدام السريع.
Character Editor: محرر الشخصية. Statistics: الخصائص. Trait: سمة. Skills: المهارات. Settings: الإعدادات.
Save / Load: حفظ / تحميل. Quest: مهمة. Journal: السجل. Bestiary: موسوعة الكائنات. Default Attack: الهجوم الافتراضي.
Hit points shown as numbers: الصحة.

## Hotkeys
Keys stay Latin. If the English shows a key letter in a label ("(S)ave", "[L]oad"), keep the Latin key in brackets
before the Arabic word ("[S] حفظ") and keep each key unique within one screen.

## Output and check
1. Write `REPO\trans_exe\ar\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "الترجمة", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON. Never use `"` inside a translation; speech in «» (no spaces inside). Arabic punctuation ، ؛ ؟, no space before punctuation.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=ar PYTHONUTF8=1 python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
