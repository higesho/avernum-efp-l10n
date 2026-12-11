# Avernum: Escape From the Pit — Korean style sheet (ko-KR)

A dark-fantasy RPG. A party of adventurers has been exiled to Avernum, a vast underground
world. Write Korean that reads like a well-localized Korean PC RPG: natural, not literal.
Do not add or drop meaning. Follow 표준어 and the 한글 맞춤법 spacing rules (띄어쓰기).

## 1. Register by text type
| Type | How to recognize it | Register |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | 해라체 (-다, -었다). Usually no subject; the party is 일행 when needed. Never 당신/당신들 in narration. |
| NPC speech | the parts of the English between `_ ... _` | in “ ” (Korean double quotes, U+201C/U+201D). Register by speaker → listener (section 2). |
| Party lines (choices) | `question` | in “ ” when the English uses `_..._` (as it almost always does). 해요체 to strangers, officials, merchants, elders; 반말 (해체) to enemies, criminals, monsters, children and NPCs who speak 반말 to the party; 하십시오체 to a king or emperor. Neutral words: no gendered address (오빠, 형, 누나, 언니), no dialect. |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | 해라체 plain form: 떠난다. / 공격한다. / (그녀에게 건넨다.) |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is, no ending |
| Instructions | English wholly in ( ), `textdocs`, `texthints`, tutorial text | 합니다체, imperatives in -세요 ("저널 버튼을 누르세요.") |
| Names: quests, achievements, items, places | short name-only strings | noun phrase; no final "." |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's voice (a soldier's note is curt, a royal decree formal) |

English "you" usually means the whole party. Drop it (Korean omits the subject); use 일행
or 여러분 only when the sentence needs a subject. 당신 sounds distant or hostile in Korean:
use it only where the original is hostile or eerie.

## 2. NPC voices
- Decide each speaker's register from status, age, personality and situation, and keep it
  for the whole file and across files (voices notes, see the brief).
- Typical choices:
  - officials, merchants, ordinary townsfolk meeting the party: 해요체 or 하십시오체
  - soldiers, guards: 하십시오체 to superiors, 해요체/하게체 to the party; gruff veterans 해체
  - bandits, thugs, brutes: 반말 (해체/해라체)
  - kings, emperors, archmages, great demons: authoritative 해라체 or 하오체, first person 나 / 짐 (emperor) / 나 (demon)
  - old people: 하게체 or 해요체; do not overdo archaic endings
  - Slithzerikai (lizard men): keep hissing ("스스스", "쉬익"); stiff, plain 해라체
  - goblins, ogres, trolls: broken, simple Korean **only when the English is broken**; a fluent ogre speaks normally
- One register per speaker → listener pair. Mixing 해요 and 합니다 within one speech is the most
  common mistake: do not.
- Honorific -시- for the subject only when the speaker honours that person (손님이 오셨군요), never for the speaker's own actions.

## 3. Symbols and format (**must**)
- Punctuation is ASCII as in modern Korean: . , ! ? : ; ( ). A space after . , ! ? : as in English.
- No full-width forms (。、！？（）「」 are Japanese/Chinese — never use them).
- `_text_` speech → “text”. Quote inside a quote → ‘ ’. Never leave `_` in the translation.
- Ellipsis: ... (three periods). Dash: ― or rephrase.
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Never use `"` or `\` in a translation (they break the script syntax).
- Numbers and counters without a space: 100골드, 3턴, 5피트, 10칸.

## 4. Runtime-joined text and particles (**must**)
The game puts names and numbers into some strings at run time. Korean particles depend on the
last syllable of that word, so write a **particle marker** `{A/B}` right after the place where
the word is inserted; the game picks A after a final consonant and B after a vowel:
`{이/가}` `{을/를}` `{은/는}` `{과/와}` `{으로/로}` `{아/야}` `{이나/나}` `{이에요/예요}` `{이라는/라는}`.
- `print_named_str`: the game shows "<name> <your text>". Your text must **start** with a marker,
  which attaches it to the name with no space: `doesn't respond.` → `{은/는} 응답하지 않는다.`,
  `splits in two!` → `{이/가} 둘로 갈라졌다!`. To attach without a particle use `{}`:
  `'s eyes glow.` → `{}의 눈이 빛난다.`
- Units with a `code` field are pieces joined with values: read `code` and make the joined result natural.
- Use markers only right after a run-time value. Everywhere else write the correct particle yourself.
- Never drop a particle to dodge the problem, and never write the machine-like 을(를) form.

## 5. Length limits (bytes: a Hangul syllable = 2 bytes, ASCII letters, digits, spaces and punctuation = 1)
| Kind | Limit |
|---|---|
| any one string | 510 bytes; with `max`, at most that many characters |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 bytes (9 syllables) |
| `it_name` | 25 bytes (12 syllables) |
| `give_char_text_bubble` | 39 bytes |
| `print_named_str` | 230 bytes |
Shorten by rephrasing, never by cutting a name. Markers count too ({이/가} = 7 bytes).

## 6. Character set
The game text is EUC-KR (KS X 1001): it holds the 2,350 common Hangul syllables, “ ” ‘ ’ … · ― and ASCII.
Rare syllables such as 똠 햏 뷁 펲 샾 쌰 쬬 뢔 쎼 잌 숖 are **not** available — the checker reports
them; rephrase or choose another transliteration. No Hanja, no emoji, no full-width letters.

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly**, also in possessive and plural forms.
- Transliterate other names by the 외래어 표기법 (National Institute of Korean Language) from the
  English pronunciation: V → ㅂ, F → ㅍ, Z → ㅈ, TH → ㅅ/ㄷ. Avernum → 아버넘.
- Translate meaningful names (Great Cave → 대동굴, Spider Lord → 거미 군주, Tower of Magi → 마법사의 탑).
- Titles follow the name, as in Korean: Mayor Evelyn → 에블린 시장, Captain Johnson → 존슨 대장,
  King Micah → 마이카 왕, Emperor Hawthorne → 호손 황제, Ward Sylow → 사일로 위사.
  Archmage, Sage and Dervish go first: 대마법사 에리카, 현자 마일스, 수행자 카조스.
- Mage = 마법사, Priest = 사제, mage spells = 마법, priest spells = 기도.

## 8. Common vocabulary (name parts; use these when the glossary has no entry)
- Roles: Soldier 병사 / Warrior 전사 / Berserker 광전사 / Rebel 반역자 / Sorcerer 마술사 / Mage 마법사 / Priest 사제 /
  Shaman 주술사 / Rogue 도적 / Archer 궁수 / Guard 경비병 / Captain 대장 / Mayor 시장 / Merchant 상인 / Smith 대장장이 /
  Bandit 산적 / Cultist 광신도 / Archmage 대마법사 / Hedge Wizard 떠돌이 마법사
- Peoples and monsters: Goblin 고블린 / Ogre 오우거 / Troll 트롤 / Giant 거인 / Slith 슬리스 / Slithzerikai 슬리스제리카이 /
  Nephil 네필 / Nephilim 네필림 / Vahnatai 바나타이 / Human 인간 / Basilisk 바실리스크 / Drake 드레이크 / Dragon 드래곤 /
  Imp 임프 / Demon 악마 / Golem 골렘 / Skeleton 해골 / Zombie 좀비 / Ghoul 구울 / Ghost 유령 / Shade 망령 / Wraith 레이스 /
  Spirit 영혼 / Elemental 정령 / Bat 박쥐 / Rat 쥐 / Lizard 도마뱀 / Spider 거미 / Beetle 딱정벌레 / Roach 바퀴벌레 /
  Slime 슬라임 / Fungus 균류 / Worm 벌레 / Serpent 큰뱀 / Wolf 늑대 / Bear 곰 / Cow 소 / Hatchling 새끼 / Lord 군주 / Queen 여왕 / King 왕
- Weapons: Sword 검 / Broadsword 브로드소드 / Dagger 단검 / Knife 칼 / Spear 창 / Halberd 할버드 / Mace 메이스 / Axe 도끼 /
  Hammer 해머 / Staff 지팡이 / Wand 완드 / Rod 로드 / Bow 활 / Arrows 화살 / Javelins 투창 / Darts 다트 / Razordisks 칼날 원반
- Armour, jewellery: Armor 갑옷 / Chain Mail 사슬 갑옷 / Breastplate 흉갑 / Plate 판금 갑옷 (in armour names; a plain Plate is 접시) /
  Robes 로브 / Cloak 망토 / Shield 방패 / Buckler 버클러 / Helm 투구 / Cap 모자 / Boots 장화 / Gauntlets 건틀릿 / Gloves 장갑 /
  Belt 허리띠 / Ring 반지 / Amulet 아뮬렛 / Necklace 목걸이 / Bracelet 팔찌 / Band 팔찌 / Pendant 펜던트 / Charm 부적
- Places: portal 포털 / pylon 전송 기둥 / Fort 요새 (Fort Avernum → 아버넘 요새) / Cave 동굴 / Tunnel 터널 / Gate 관문 /
  Tower 탑 / Castle 성 / Pit 구덩이 / Pub 선술집 / Inn 여관
- Consumables, materials: Potion 물약 / Elixir 영약 / Brew 약 / Herbs 약초 / Scroll 두루마리 / Crystal 수정 / Gem 보석 /
  Pelt 모피 / Skin 가죽 / Fang 송곳니 / Ichor 체액 / Key 열쇠 / Book 책 / Spellbook 주문서 / Note 쪽지 / Letter 편지
- Modifiers: Iron 철 / Steel 강철 / Bronze 청동 / Silver 은 / Gold 금 / Mithral 미스릴 / Magic 마법 / Enchanted 마력이 깃든 /
  Blessed 축복받은 / Cursed 저주받은 / Fine 고급 / Rusty 녹슨 / Giant, Huge 거대한 / Minor 하급 / Major 상급
- Money: coins, gold → 골드 (digits stay digits).

## 9. Fixed decisions
- Length units stay as in the English: feet → 피트, miles → 마일, inches → 인치. Never convert to metres.
- Difficulty names: 캐주얼, 노멀, 하드, 토먼트.
- Ward (an Avernum army rank) = 위사, after the name. Not a prison warden.
- Message labels such as "Open Door:" → "문 열기: " (colon and one space).
- The four-syllable password to the surface Kro, Bas, Eng, Kai stays in Latin letters in ‘ ’: ‘Kro’; spoken all together ‘Kro Bas Eng Kai’.
- The password 'Disaster' → ‘재앙’; 'Icarus' → ‘이카로스’ (the party's answer: 이카로스.); 'Ankh' → ‘앙크’.
- Members of the spider clan all call themselves "Spider": as a name or address 스파이더, as a species 거미.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → 책을 가지고 있어요. (그녀에게 건넨다.)
- Skill Dual Wielding → 쌍수 무기술; the equipment label 'Dual Wield' → 쌍수.
- The credits list of people keeps the names in Latin letters.
- Archmage Erika speaks with haughty, sardonic authority: 반말 (해라체/해체) to the party, never 해요체, no honorific address (no 전사님/용사님). The party answers her in 해요체.
- The party's "Tell me more." → 더 자세히 말해 주세요. (or 더 말해 봐. in 반말 scenes)
- Translationese to avoid: ~에 대한 everywhere, ~을 가지고 있다 for "have" when 있다 works, ~되어지다, stacked 의,
  -들 on every plural, 그/그녀 in every sentence (prefer the name or nothing).
