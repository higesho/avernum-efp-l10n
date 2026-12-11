# Avernum: Escape From the Pit — Simplified Chinese style sheet (zh-CN)

A dark-fantasy RPG. A party of four adventurers has been exiled to Avernum, a vast underground
world ruled from the surface by a cruel Empire. Write the Chinese of a well-made mainland PC RPG
localization: natural, fluent 现代汉语, never word-for-word (no 翻译腔). Do not add or drop meaning.
Simplified characters as in 《通用规范汉字表》, mainland vocabulary (保存, 设置, 鼠标, 信息, 窗口).

## 1. Register by text type
| Type | How to recognize it | Chinese |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | Plain written narration in the present, like the English. The party is **你们** when a subject is needed ("你们走进一个黑暗的洞穴。"); usually no subject ("这里躺着一具骷髅。"). Never 您 in narration. |
| NPC speech | the parts of the English between `_ ... _` | in “ ” (section 3). Address by speaker → party (section 2). |
| Party lines (choices) | `question` | in “ ” when the English uses `_..._` (almost always). The party speaks as a group: **我们**. Address the listener as section 2 fixes for that pair. |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | No quotes; a short verb phrase with 。: 离开。/ 攻击。/ 拉动拉杆。In parentheses a narration phrase: （把它交给她。） |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is |
| Instructions, help, tutorial | English wholly in ( ), `textdocs`, `texthints`, tutorial text | address the player with **你**: "按 J 键打开日志。" |
| Names: quests, achievements, items, places | short name-only strings | noun phrase, no final 。 |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's own voice (a soldier's note is curt, an imperial decree formal and somewhat 文言-flavoured) |

English "you" in dialogue is nearly always the whole party: 你们 (or 各位/诸位 when respectful).
Singular 你/您 only when the English clearly speaks to one person.

## 2. NPC voices (**decide per speaker and keep it**)
| Voice | Use for |
|---|---|
| polite: 各位 / 诸位 to the party, 您 to one person, 请…, courteous wording | officials, officers, merchants, priests, nobles, polite townsfolk |
| plain: 你们 / 你, everyday spoken Chinese | soldiers among comrades, rough but friendly folk, children, people who know the party, bandits, monsters, villains |
| haughty: 你们, curt, no courtesy words; 尔等 only for ancient or demonic beings | archmages, tyrants, demons, great dragons |

- The party answers with 您 (one listener) / 各位 to kings, officials, elders, priests and polite strangers,
  and with 你/你们 to enemies, criminals, monsters, children and anyone who speaks plainly to them.
- One voice per speaker → listener pair. Do not switch between 您 and 你 within one speaker.
- The Emperor speaking as ruler may call himself 朕 only where the English is imperial and formal; otherwise 我.
- Slithzerikai (lizard men): stiff, formal; keep the hissing ("嘶……") only where the English hisses.
- Goblins, ogres, trolls: broken Chinese (short, ungrammatical, wrong measure words) **only when the English is broken**.
- No dialect, no internet slang (no 666, 打call, 给力), no modern loanwords in the fantasy world.

## 3. Symbols and format (**must**)
- Full-width punctuation after Chinese: ，。、！？：；（）. A list of items uses 、. Latin letters and digits are half-width.
- Speech `_text_` → “text” (U+201C … U+201D). Quote inside a quote → ‘text’ (U+2018 … U+2019).
  Never leave `_` in the translation. Never use 「」『』 or straight " in a translation.
- Ellipsis: …… (two U+2026). Dash: —— (two U+2014). Never "..." or 。。。
- Interpunct between the parts of a transliterated full name: · (U+00B7): 约翰·史密斯.
- No space between Chinese characters, and no space between Chinese and digits or Latin letters (5英尺, 100金币, 按J键).
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Never use `"` or `\` in a translation (they break the script syntax).
- Book and song titles in 《》.

## 4. Runtime-joined text
- `print_named_str`: the game shows "<name><your text>" with **no space** in Chinese (e.g. "哥布林", "奥尔德斯").
  Write the predicate so the result is a sentence: `doesn't respond.` → `没有回应。`, `splits in two!` → `分裂成了两半！`
- Units with a `code` field are pieces joined with values: read `code` and make the joined result natural.
  Numbers need a measure word: `%d gold` → `%d金币`, `%d creatures` → `%d个生物` / `%d只怪物`.
- When the code closes a piece with ASCII punctuation (`"(Difficulty: " + n + ")"`), open it with the matching
  half-width mark so the pair matches: `(难度：` + n + `)`.

## 5. Length limits (bytes: a Chinese character or full-width mark = 3 bytes; ASCII = 1)
| Kind | Limit |
|---|---|
| any one string | 510 bytes (170 characters); with `max`, keep within the limit the checker gives |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 bytes (6 characters) |
| `it_name` | 25 bytes (8 characters) |
| `give_char_text_bubble` | 39 bytes (13 characters) |
| `print_named_str` | 230 bytes |
Chinese is usually shorter than English. In a name field, when a titled name does not fit, drop the title
in that field only. Never cut a transliterated name.

## 6. Grammar points
- Measure words between number and noun (三瓶药水, 两把剑, 一位法师); 们 only for people and never after a number.
- 他 for men and unknown gender, 她 for women, 它 for animals, monsters and things. Characters keep the gender the original gives them.
- Avoid translationese: stacked 的 (≤ 2 per phrase), 被 for every passive, 一个 before every noun, 进行/作出 + verb,
  a pronoun in every clause, "当……的时候" for every "when", English word order in long sentences (split them).
- Rhythm: short clauses joined by ，; use 四字词 where they fit naturally, but not in every line.

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly.**
- Transliterate other personal and place names after the 新华社 transcription tables (译音表), from the English
  pronunciation: Aldous → 奥尔德斯, Erika → 埃丽卡, Hawthorne → 霍索恩, Micah → 米卡. Use established Chinese
  forms where they exist (Icarus 伊卡洛斯, Prometheus 普罗米修斯). Women's names may take the usual feminine
  characters (丽, 娜, 莎, 琳, 黛) as Xinhua does.
- Translate meaningful names (Great Cave → 大洞穴, Tower of Magi → 法师之塔, Spider Lord → 蜘蛛领主).
- Titles: office titles after the name (伊芙琳镇长, 约翰逊队长, 米卡国王, 霍索恩皇帝, 西洛卫长);
  epithet titles before it (大法师埃丽卡, 贤者迈尔斯).
- Fort X → X堡 (Fort Avernum → 阿弗纳姆堡, Fort Dranlon → 德兰隆堡).
- Mage = 法师, Priest = 牧师, mage spells = 法术, priest spells = 祷言.

## 8. Common vocabulary (use when the glossary has no entry)
- Roles: Soldier 士兵 / Warrior 战士 / Berserker 狂战士 / Rebel 反抗者 / Sorcerer 术士 / Mage 法师 / Priest 牧师 /
  Shaman 萨满 / Rogue 盗贼 / Archer 弓箭手 / Guard 守卫 / Captain 队长 / Mayor 镇长 / Merchant 商人 / Smith 铁匠 /
  Bandit 强盗 / Cultist 邪教徒 / Archmage 大法师 / Hedge Wizard 野法师
- Peoples and monsters: Goblin 哥布林 / Ogre 食人魔 / Troll 巨魔 / Giant 巨人 / Slith 斯利斯人 / Slithzerikai 斯利泽里凯人 /
  Nephil 奈菲尔人 (pl. Nephilim 奈菲林) / Nepharim 奈法林 / Vahnatai 瓦纳泰人 / Human 人类 / Basilisk 蛇怪 /
  Drake 亚龙 (lesser kin of dragons) / Dragon 巨龙 / Imp 小恶魔 / Demon 恶魔 / Golem 魔像 / Skeleton 骷髅 / Zombie 僵尸 /
  Ghoul 食尸鬼 / Ghost 鬼魂 / Shade 暗影 / Wraith 怨灵 / Spirit 灵体 / Elemental 元素生物 / Bat 蝙蝠 / Rat 老鼠 /
  Lizard 蜥蜴 / Spider 蜘蛛 / Beetle 甲虫 / Roach 蟑螂 / Slime 史莱姆 / Fungus 真菌 / Worm 蠕虫 / Serpent 大蛇 / Wolf 狼 /
  Bear 熊 / Cow 牛 / Hatchling 幼崽 / Lord 领主 / Queen 女王 / King 国王 / Gremlin 小妖精 / Aranea 阿拉尼亚 /
  cave cow 洞穴牛 / gazer 窥视者 / wight 尸妖 / Ghast 尸魔 / mandrake 曼德拉草 / graymold 灰霉 / Split-Tail Clan 裂尾部族
- Lowercase species words in running text use the same Chinese as the glossary's capitalized names (aranea → 阿拉尼亚).
- Weapons: Sword 剑 / Broadsword 阔剑 / Dagger 匕首 / Knife 小刀 / Spear 长矛 / Halberd 长戟 / Mace 钉锤 / Axe 斧 /
  Hammer 战锤 / Staff 法杖 / Wand 魔杖 / Rod 权杖 / Bow 弓 / Arrows 箭矢 / Javelins 标枪 / Darts 飞镖 / Razordisks 刃盘
- Armour, jewellery: Armor 盔甲 / Chain Mail 锁子甲 / Breastplate 胸甲 / Plate 板甲 (in armour names; a household plate is 盘子) /
  Robes 长袍 / Cloak 斗篷 / Shield 盾牌 / Buckler 圆盾 / Helm 头盔 / Cap 便帽 / Boots 靴子 / Gauntlets 护手 / Gloves 手套 /
  Belt 腰带 / Ring 戒指 / Amulet 护身符 / Necklace 项链 / Bracelet 手镯 / Band 臂环 / Pendant 吊坠 / Charm 护符
- Places: portal 传送门 / pylon 传送塔 / Cave 洞穴 / Tunnel 隧道 / Gate 大门 / Tower 塔 / Castle 城堡 (the Castle of
  Avernum: 阿弗纳姆城堡) / Pit 深坑 / Pub 酒馆 / Inn 旅店 / Tavern 酒馆
- Consumables, materials: Potion 药水 / Elixir 灵药 / Brew 药剂 / Herbs 草药 / Scroll 卷轴 / Crystal 水晶 / Gem 宝石 /
  Pelt 毛皮 / Skin 兽皮 / Fang 尖牙 / Ichor 灵液 / Key 钥匙 / Book 书 / Spellbook 法术书 / Note 便条 / Letter 信
- Modifiers: Iron 铁 / Steel 钢 / Bronze 青铜 / Silver 银 / Gold 金 / Mithral 秘银 / Magic 魔法 / Enchanted 附魔 /
  Blessed 祝福 / Cursed 诅咒 / Fine 精良 / Rusty 生锈 / Giant, Huge 巨型 / Minor 次级 / Major 高级
- Money: coins, gold → 金币 (digits stay digits).
- Stats: Strength 力量 / Dexterity 敏捷 / Intelligence 智力 / Endurance 耐力 / Health 生命值 / Spell Energy 法力值 /
  Level 等级 / Experience 经验值 / Skill points 技能点 / Trait 特性

## 9. Fixed decisions
- Avernum → 阿弗纳姆. The Empire → 帝国. Emperor Hawthorne → 霍索恩皇帝.
- Length units stay as in the English world: feet → 英尺, miles → 英里, inches → 英寸. Never convert to metres.
- Difficulty names: 休闲, 普通, 困难, 折磨.
- Ward (an Avernum army rank, followed by a name: Ward Sylow) = 卫长, after the name (西洛卫长). Not a prison warden.
- Message labels such as "Open Door:" → "开门：" (full-width colon, no space after it).
- The four-syllable password to the surface Kro, Bas, Eng, Kai stays in Latin letters in ‘ ’: ‘Kro’;
  spoken all together ‘Kro Bas Eng Kai’.
- The password 'Disaster' → ‘灾难’; 'Icarus' → ‘伊卡洛斯’ (the party's answer: 伊卡洛斯。); 'Ankh' → ‘安卡’.
- Members of the spider clan all call themselves "Spider": as a name or address 蜘蛛, as a species 蜘蛛.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → “书在我们这儿。”（把它交给她。）
- Skill Dual Wielding → 双持武器; the equipment label 'Dual Wield' → 双持.
- The credits list of people keeps the names in Latin letters.
- Archmage Erika speaks with haughty, sardonic authority: 你们, curt, no courtesy words. The party answers her with 您.
- The party's "Tell me more." → “请再多说一些。” (polite listener) / “再多说点。” (plain listener).
