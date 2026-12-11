# Exe UI strings (English → Korean) — Avernum: Escape From the Pit

You translate the UI strings built into the game program into Korean.
Repository: `L:\project4\avernum-efp-l10n` (below: REPO).

## Read first
1. `REPO\trans\STYLE_ko.md` (especially sections 3, 4, 7, 8, 9)
2. `REPO\trans_exe\jobs\<job>.json` — `glossary` (must be used) and `known` (already translated strings)
3. `REPO\trans_exe\chunks\<job>.json` — the strings. Each element:
   - `id`: the string's address (output key)
   - `kind`: how it is used (table below)
   - `en`: English. `\n` is a line break: write `\n` at the same place
   - `usage` (optional): **how the string is joined with other strings, names and numbers**.
     The placeholders are written in Japanese: `[名前など]` = a name or other text, `[名前A]`/`[名前B]` = names,
     `[名前Bまたは値]` = a name or a value, `[数値]` = a number; `(推定)` = inferred.
   - `specs` (optional): printf specifiers (%d, %s ...)
   - `max_bytes` (optional): limit in bytes (Hangul syllable 2, ASCII 1)

## Register by kind
| kind | use | Korean |
|---|---|---|
| message | message log at the bottom | short 해라체 sentence (문을 열었다.). A label such as "Get Items: ..." → "아이템 줍기: ..." (colon + space) |
| sprintf | formatted string or joined piece | decide from `usage` |
| float | text floating over a character | ≤ 39 bytes, short (반격!) |
| draw / label / button / tooltip | labels, buttons, tooltips | noun phrases, short (buttons especially) |
| tutorial / help / long explanations | screens of explanation | 합니다체, imperatives -세요 |
| town | place names | follow the glossary |
| loading | loading screen | "~ 불러오는 중" |

**Developer debug messages** ("NULL item given to ability engine.", "abil_can_target_this_char called prematurely.",
"script failure: Invalid identifier" — internal names or error reports) are **not translated: copy the English**.

## printf specifiers (must)
- Keep `%d` `%s` `%%` etc.: the same kinds and the same number as the English. `%%` shows "%".
- To reorder for Korean word order, make **all** of them positional (`%1$s` `%2$d`, numbered in English order).
  Do not mix positional and plain ones. Example: `"%s gives %d gold."` → `"%1$s{이/가} %2$d골드를 주었다."`

## Joined pieces (strings with `usage`)
The game builds sentences from pieces ("name + ' attacks ' + name"). The order cannot change, so translate
each piece so that the joined result reads naturally in Korean.
- A piece that follows a name or value starts with a **particle marker** right after it (STYLE_ko.md section 4):
  `[이름] + ' is wounded by spines.'` → `{이/가} 가시에 찔려 상처를 입었다.`
  `[이름A] + ' overwhelms ' + [이름B] + ' with terror.'` → `' overwhelms '` = `{이/가} `, `' with terror.'` = `{을/를} 공포로 압도했다.`
- Drop the English leading space when the piece starts with a marker; keep a leading indent of two spaces (`'  Costs %d.'`).
- Where the order cannot work, use symbols: `[A] + ' attacks ' + [B] + '. (' + [n] + '%)'` →
  `' attacks '` = `{이/가} 공격 → `, `'. ('` = ` (`, `'%)'` = `%)`.
- **A piece used in several `usage` lines must work in all of them.**
- After a `[数値]` with nothing written after it, the game often adds a "." that cannot change: make the text read well with it.
- coins / gold → 골드.

## UI terms (same as the script translation)
Difficulty: 캐주얼 / 노멀 / 하드 / 토먼트. Dual Wield (equipment label): 쌍수. Dual Wielding (skill): 쌍수 무기술.
spell energy: 주문력. health: 체력. action points: 행동력. experience: 경험치. level: 레벨.
Mage Spell: 마법. Priest Spell: 기도. Cast Mage Spell: 마법 시전. Cast Priest Spell: 기도 시전.
Encumbrance: 무게. Fatigue: 피로. Inventory: 소지품. Junk Bag: 잡동사니 가방. Quick Use Items: 빠른 사용 아이템.
Character Editor: 캐릭터 편집기. Statistics: 통계. Trait: 특성. Skills: 기술. Settings: 설정.
Save / Load: 저장 / 불러오기. Quest: 퀘스트. Journal: 일지. Bestiary: 몬스터 도감. Default Attack: 기본 공격.

## Output and check
1. Write `REPO\trans_exe\ko\<job>.json` (UTF-8 JSON, Write tool): `{"0x5cbddc": "번역", ...}` with every id.
   An English `\n` is written `"\\n"` in JSON.
2. Check (Bash): `cd /l/project4/avernum-efp-l10n && python -I tools/check_exe_chunk.py trans_exe <job>`
   (messages are in Japanese). Fix until there are no errors (E). Fix warnings (W) for untranslated text or unused glossary terms.
3. Report briefly: strings done, warnings left, terms you decided, up to 5 unsure places.
