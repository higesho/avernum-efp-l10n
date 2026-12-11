# Traditional Chinese (Taiwan) review — Avernum: Escape From the Pit

The game is a fantasy RPG (exiles in an underground world). Its Simplified Chinese translation was
converted to Traditional Chinese for Taiwan with OpenCC `s2twp` (Taiwan characters + Taiwan
vocabulary), and quotes became 「 」 / 『 』. Some obvious mainland expressions were already fixed
(這兒→這裡, 活兒→活, 資訊→訊息, 獲取→取得 …). You review one job file as a Taiwanese editor.

Each line of the job file is `id<TAB>text` (a real line break inside a text is shown as `\n`).

## What to fix (only these)

1. **Wrong character from one-to-many conversion.** OpenCC picks one traditional character per
   simplified one and sometimes picks wrong, e.g. 干→乾/幹/干, 发→發/髮, 后→後/后 (皇后), 面→面/麵,
   只→只/隻, 里→裡/里 (公里, 鄰里), 钟→鐘/鍾, 冲→衝/沖, 制→制/製, 复→復/複/覆, 斗→鬥/斗,
   松→鬆/松, 卷→卷/捲, 采→採/采, 云→雲/云, 征→征/徵, 舍→舍/捨, 郁→郁/鬱, 胡→胡/鬍,
   须→須/鬚, 回→回/迴, 托→托/託, 占→占/佔, 周→周/週, 游→游/遊, 了→了/瞭, 向→向/嚮,
   志→志/誌, 借→借/藉, 划→划/劃, 恶→惡/噁, 系→系/係/繫, 历→歷/曆, 尽→盡/儘, 准→准/準,
   台→台/臺 (both are fine in Taiwan — do not churn), 余→餘/余, 获→獲/穫, 汇→匯/彙.
   Example errors: 我們乾的活 → 我們幹的活, 皇後 → 皇后, 表麵 → 表面, 鬥篷 → 斗篷.
2. **Mainland-only words or turns of phrase** that read as foreign to a Taiwanese player:
   remaining erhua (…兒 where Taiwan would not use it; keep 女兒, 兒子, 嬰兒, 孤兒 etc.),
   質量 meaning quality (→ 品質), 水平 meaning skill level (→ 水準), 搞 / 咋 / 啥 where clearly
   northern, 視頻, 信息 (→ 訊息), 土豆, mainland-specific slang or idioms, 激活, 創建 (→ 建立),
   加載 (→ 載入), 菜單 (→ 選單), etc. Replace with natural Taiwan Mandarin of the same tone.
3. Plain conversion garbage (a character that makes no sense in context).

## What NOT to change

- Meaning, tone, register (你們 / 您 / 各位), sentence structure of fluent lines: do not polish.
- Proper names and game terms (people, places, creatures, spells, items, skills, 法力值, 生命值,
  阿弗納姆, 你們 for the party). Do not change a name even if you would transliterate it differently.
- Placeholders and markup: `%d`, `%s`, `%%`, `|`, `_`, `\n`, `<…>`, ASCII letters and digits.
- Punctuation, unless it is clearly broken. 「 」 outside, 『 』 inside is correct.
- Characters that are simply valid Taiwan variants (台/臺, 着 vs 著 is already 著, 裡 is correct).

Be conservative: change only what is wrong or clearly mainland-flavoured. Most lines need nothing.

## Output

Write a JSON array to the output path given in your task (use the Write tool, UTF-8):

    [{"id": 3265, "old": "我們乾的活", "new": "我們幹的活", "why": "乾→幹 (do)"}, …]

- `old` must be an exact substring of the text with that `id`, long enough to be unique in it,
  and must not span a `\n`.
- One object per change; several objects may share an id.
- Write `[]` if nothing needs fixing.

Finish with one line: the number of changes and the most common kinds.
