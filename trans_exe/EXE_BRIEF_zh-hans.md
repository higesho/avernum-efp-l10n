# Exe UI strings (English → Simplified Chinese) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into Simplified Chinese (zh-CN).
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_zh-hans.md` (especially sections 1, 3, 4, 5, 6, 8, 9)
2. `REPO\trans_exe\jobs_zh-hans\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in bytes (a Chinese character or full-width mark is 3 bytes, ASCII 1)

## Register by kind
| kind | use | Chinese |
|---|---|---|
| message | message log at the bottom | short narration sentence ("门开了。", "门锁着。"). A label such as "Get Items: ..." → "拾取物品：..." (full-width colon, no space after it) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 bytes (13 characters), short ("反击！") |
| draw / label / button / tooltip | labels, buttons, tooltips | short noun or verb: "保存", "读取", "取消", "完成" |
| tutorial / help / long explanations | screens of explanation | address the player with **你** ("点击……", "按……键") |
| town | place names | follow the glossary |
| loading | loading screen | "正在加载……" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for Chinese word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"%s gives you %d gold."` → `"%1$s给了你们%2$d金币。"`
- No space around a specifier inside Chinese text (`获得%d点经验值。`).

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in Chinese, with **no spaces** between Chinese words:
drop the English leading/trailing spaces of a piece when both sides of the join are Chinese.
- `[名前] + ' is wounded by spines.'` → `'被尖刺刺伤了。'`
- `[名前A] + ' overwhelms ' + [名前B] + ' with terror.'` → `'以恐惧压倒了'` + `'。'` (or rephrase: `'让'` + `'陷入恐惧。'`)
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- Numbers need measure words: `[数値] + ' gold'` → `'金币'`, `' points'` → `'点'`.

## UI terms (same as the script translation)
Difficulty: 休闲 / 普通 / 困难 / 折磨. Dual Wield (equipment label): 双持. Dual Wielding (skill): 双持武器.
spell energy: 法力值 (short: 法力). health: 生命值 (short: 生命). action points: 行动点 (AP). experience: 经验值. level: 等级.
Mage Spell: 法术. Priest Spell: 祷言. Cast Mage Spell: 施放法术. Cast Priest Spell: 念诵祷言.
Encumbrance: 负重. Fatigue: 疲劳. Inventory: 物品栏. Junk Bag: 杂物袋. Quick Use Items: 快捷物品.
Character Editor: 角色编辑器. Statistics: 属性. Trait: 特性. Skills: 技能. Settings: 设置.
Save / Load: 保存 / 读取. Quest: 任务. Journal: 日志. Bestiary: 怪物图鉴. Default Attack: 默认攻击.

## Hotkeys
If the English shows a key letter in a label ("(S)ave", "[L]oad"), keep the Latin letter after the Chinese
word in full-width parentheses: "保存（S）", "读取（L）". Keep the key the English uses.

## Output and check
1. Write `REPO\trans_exe\zh-hans\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "译文", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON. Never use `"` inside a translation; speech in “ ”.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && L10N_LANG=zh-hans PYTHONUTF8=1 python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
