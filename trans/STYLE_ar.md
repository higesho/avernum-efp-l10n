# Avernum: Escape From the Pit — Arabic style sheet (Modern Standard Arabic)

A dark-fantasy RPG. A party of four adventurers has been exiled to Avernum, a vast underground
world ruled by a cruel Empire on the surface. Write Modern Standard Arabic (الفصحى) that reads like a
well-localized Arabic PC RPG: natural, idiomatic, never word-for-word. Do not add or drop meaning.
The skill guide behind these rules: game-localization skill, references/target/ar/guide.md.

The game draws Arabic right to left, letter forms joined, Latin names and digits left to right. Write
the text in normal (logical) order, exactly as you would type it. Never use presentation forms
(U+FB50-FEFF), never reverse text.

## 1. Address and register by text type
| Type | How to recognize it | Arabic |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | Present tense like the English. The party (four people) is **أنتم**: «تدخلون كهفًا مظلمًا.» «عنكبوت يحدّق إليكم.» Often no "you" is needed («هيكل عظمي ملقى هنا.»). |
| NPC speech | the parts of the English between `_ ... _` | in « » (section 3). An NPC speaking to the party uses the **plural أنتم** (masculine plural for the mixed group): «أهلًا بكم في حصن أفيرنوم.» |
| Party lines (choices) | `question` | in « » when the English uses `_..._` (almost always). The party speaks as a group: **نحن** («نريد أن نشتري شيئًا.»). Address the listener in the **singular of their gender** (أنتَ / أنتِ): «أخبرنا المزيد.» to a man, «أخبرينا المزيد.» to a woman. |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | No quotes; a verbal noun (مصدر): «المغادرة.» «الهجوم.» «سحب الرافعة.» In parentheses a narration sentence: (تعطونها إياه.) |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is |
| Instructions, help, tutorial | English wholly in ( ), `textdocs`, `texthints`, tutorial text | address the player with the **masculine singular imperative**, as Arabic platforms do: «اضغط J لفتح السجل.» |
| Names: quests, achievements, items, places | short name-only strings | noun phrase, no final "." |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's own voice (a soldier's note is curt, a decree formal) |

English "you" in dialogue is nearly always the whole party: أنتم. Singular only when the English clearly
speaks to one person.

## 2. Speakers (**decide per speaker and keep it**)
- Record in `_voices` for every speaker: **gender** (or "unknown"), tone toward the party (formal, curt, rough,
  haughty), personality, and how the party addresses them (أنتَ or أنتِ, plus any title: سيدي، سيدتي، مولاي).
- The gender of the listener decides every verb, pronoun and adjective the party uses toward them
  (أنتَ تعرف / أنتِ تعرفين، لكَ / لكِ، مستعدّ / مستعدّة). Mixing them for the same NPC is the most common
  mistake: do not. A group of listeners: أنتم; two: أنتما.
- Politeness lives in titles and wording, not in pronouns: سيدي (sir), سيدتي (madam), مولاي (my lord, to kings),
  جلالتك (your majesty).
- Kings and the Emperor use "أنا" unless the English uses "we" for himself (then نحن). Demons and great dragons:
  authoritative, classical word choice (إنّ، لقد، أيها الفاني).
- Slithzerikai (lizard men): stiff and formal; hiss only where the English hisses, by repeating س (سسسنعم، أنتمسسس).
- Goblins, ogres, trolls: broken Arabic (wrong agreement, missing particles) **only when the English is broken**.
- Characters keep the gender the original gives them. Never write slash forms (مستعد/ة) and never rewrite
  into gender-neutral wording.

## 3. Symbols and format (**must**)
- Speech `_text_` → «text» (no spaces inside the guillemets). Quote inside a quote → “text”.
  Never leave `_` in the translation. Never use straight " or \.
- Arabic punctuation: comma ، semicolon ؛ question mark ؟. Exclamation ! colon : full stop . as usual.
  **No space before** any punctuation, one space after. Never Latin , ; ? in Arabic text.
- The conjunction و and the prepositions ب ل ك ف are joined to the next word (وذهب، بالسيف، للملك).
- Ellipsis: … (U+2026). Dash: – or — with spaces.
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Digits: Western 0-9 (not ٠-٩). A space between number and noun: 10 أقدام، 100 قطعة ذهبية.
- **No harakat** (ً ٌ ٍ َ ُ ِ ّ ْ): the game cannot draw them. Write plain letters; choose words that are clear without them.
  Tanween alef stays (شكرًا is written شكرا on screen; write شكرًا or شكرا, both are fine).
- Spelling: hamza correct (إلى، أنت، سأل، مسؤول، شيء), ى only where standard (على، إلى، حتى، مستشفى), ة vs ه correct.
- Characters available: ASCII, the Arabic letters ء-ي, tatweel ـ, ، ؛ ؟ ٪ « » “ ” ‘ ’ … – — °.
  Persian/Urdu letters (ی ک گ پ چ) and Arabic-Indic digits are rejected by the checker.

## 4. Runtime-joined text
- `print_named_str`: the game shows "<name> <your text>" (a name like "غوبلن" or "Aldous"). Write the predicate
  so that the result is a sentence with the name as subject: `doesn't respond.` → `لا يستجيب.`,
  `splits in two!` → `ينقسم إلى اثنين!` The name can be male or female; use the **masculine singular** (the game
  cannot choose), unless the chunk shows the speaker is a known woman.
- Units with a `code` field are pieces joined with values: read `code` and make the joined result natural.
  Arabic word order often needs the name first: a label form («الهدف: %s») is acceptable when nothing natural works.
- Numbers joined at run time ("You find %d gold.") cannot change the noun with the count: write the label
  pattern «تجدون ذهبًا: %d.» or a noun that works with any count («%d قطعة ذهبية» is acceptable).

## 5. Length limits (bytes: an Arabic letter is 2 bytes, ASCII 1)
| Kind | Limit |
|---|---|
| any one string | 510 bytes; with `max`, keep within the limit the checker gives |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 bytes (about 9 letters) |
| `it_name` | 25 bytes (about 12 letters) |
| `give_char_text_bubble` | 39 bytes |
| `print_named_str` | 230 bytes |
In tight name fields choose the shortest natural wording (جرعة شفاء، not جرعة شفاء الجروح). Never cut a word.
When a titled name does not fit, drop the title in that field only; in running text always write the full title.

## 6. Grammar
- Agreement: adjectives follow the noun in gender, number and definiteness (السيف الحديدي، سيوف حديدية).
  Non-human plurals take feminine singular agreement (الغيلان تهاجم، الأبواب مغلقة).
- Numbers written in words in running text follow Arabic rules: 1-2 after the noun (سيف واحد، سيفان);
  3-10 opposite gender + plural (ثلاثة سيوف، ثلاث جرعات); 11-99 singular accusative (خمسة عشر سيفًا);
  100+ singular genitive (مئة سيف). Digits in running text: same noun forms.
- Use the dual for exactly two (تحتاجون إلى مفتاحين).
- Verb-first sentences agree in gender but stay singular (قال الحراس، جاءت الحارسات).
- Avoid translationese: passive "تمّ + مصدر" for every English passive, "من قبل" for "by", starting sentences with
  هو/هي, English word order, literal idioms. Prefer active verbs and natural Arabic connectors (ثم، لكنّ، إذ، حينئذ).

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly**, with ال, attached prepositions and agreement as Arabic needs
  (الكهف العظيم، في الكهف العظيم، بالكهف العظيم).
- Transliterate personal and place names by sound, one spelling per name: a/aa ا, e/i ي (when stressed) or nothing,
  o/u و, v ف, p ب, g (hard) غ, ch تش, sh ش, th ث, j ج, final -a ا, final silent -e dropped.
  Anchors: Avernum أفيرنوم، Hawthorne هوثورن، Erika إريكا، Micah ميكا، Garzahd غارزاد، Formello فورميلو،
  Dharmon دارمون، Silvar سيلفار.
- Translate meaningful names (Great Cave → الكهف العظيم، Tower of Magi → برج السحرة، Spider Lord → سيد العناكب).
- Fort X → حصن X (حصن أفيرنوم، حصن درانلون).
- Party names (Aldous etc.) and names the player types stay in Latin letters as the game gives them.

## 8. Religion and fictional faiths (**must**)
The game has invented faiths (slith gods and goddesses, a sun cult, "holy Chance", the god of the hunt Carrunos,
shrines, priests, prayers). Translate them faithfully; nothing is cut or softened.
- Gods: إله / إلهة / آلهة / الآلهة. **Never الله** for any god of this game.
- **No Islamic formulae**: الحمد لله، إن شاء الله، سبحان الله، بسم الله، ما شاء الله، اللهم، والله.
  "Thank the gods" → شكرًا للآلهة; "By the gods" → أقسم بالآلهة; "gods willing" → إن شاءت الآلهة;
  "Heavens help us" → لتعنّا السماوات; "Good heavens" → يا للسماء; "gods-forsaken" → الذي هجرته الآلهة.
- **No Islamic ritual words** for these faiths: not صلاة، وضوء، مسجد، قبلة، حج، إمام، قرآن، سورة، نبي.
  Use: pray → يدعو / يبتهل، prayer → دعاء / ابتهال، worship → يعبد / عبادة، temple → معبد، shrine → مزار،
  altar → مذبح، priest/priestess → كاهن / كاهنة، holy → مقدّس، church (Church of the All-Knowing Goodness) → كنيسة،
  sacrifice → قربان / تضحية، prophecy → نبوءة، savior → مُخلّص، cult → طائفة، cultist → عضو الطائفة.
- Demons → شياطين (sing. شيطان)، imp → عفريت، undead → الموتى الأحياء. Alcohol: ale → جعة، wine → نبيذ،
  tavern → حانة، inn → نُزل، drunk → سكران. Gambling: dice → نرد، gambling hall → دار القمار.

## 9. Common vocabulary (use when the glossary has no entry)
- Roles: Soldier جندي / Warrior محارب / Rebel متمرد / Sorcerer مشعوذ / Mage ساحر / Priest كاهن / Shaman شامان /
  Rogue لص / Archer رامٍ (رامي السهام) / Guard حارس / Captain نقيب / Commander قائد / Mayor عمدة / Merchant تاجر / Smith حدّاد /
  Bandit قاطع طريق / Archmage كبير السحرة
- Peoples and monsters: Goblin غوبلن / Ogre أوغر / Troll ترول / Giant عملاق / Slith سليث (pl. السليث) /
  Nephil نفيل (pl. النفيليم) / Vahnatai فاناتاي / Human بشري / Basilisk بزلسك / Dragon تنين /
  Golem غولم / Skeleton هيكل عظمي / Zombie زومبي / Ghoul غول / Ghost شبح / Wraith طيف / Spirit روح /
  Elemental روح عنصرية / Drake دريك (not تنين صغير: compound names must fit 19 bytes) / Bat خفاش / Rat جرذ / Lizard سحلية / Spider عنكبوت / Beetle خنفساء / Slime هلام /
  Fungus فطر / Worm دودة / Serpent أفعى / Wolf ذئب / Bear دب
- Weapons: Sword سيف / Broadsword سيف عريض / Dagger خنجر / Spear رمح / Halberd مطرد / Mace دبوس / Axe فأس /
  Hammer مطرقة / Staff عصا / Wand صولجان سحري / Bow قوس / Arrows سهام / Javelins حراب / Darts نبال صغيرة
- Armour, jewellery: Armor درع / Chain Mail درع زرد / Breastplate درع صدر / Robes رداء / Cloak عباءة / Shield ترس /
  Helm خوذة / Boots جزمة / Gauntlets قفازات حديدية / Gloves قفازات / Belt حزام / Ring خاتم / Amulet تميمة /
  Necklace قلادة / Bracelet سوار
- Places: portal بوابة سحرية / Cave كهف / Tunnel نفق / Gate بوابة / Tower برج / Castle قلعة (the Castle: القلعة) /
  Pit حفرة (a great chasm: هاوية) / Tavern حانة / Inn نُزل
- Consumables: Potion جرعة / Elixir إكسير / Herbs أعشاب / Scroll لفافة / Crystal بلّورة / Gem جوهرة / Pelt فرو /
  Fang ناب / Key مفتاح / Book كتاب / Spellbook كتاب تعاويذ / Note ورقة / Letter رسالة
- Magic: spell تعويذة / mage spells تعاويذ السحر / priest spells تعاويذ الكهنوت / Spell Energy الطاقة السحرية
- Stats: Strength القوة / Dexterity البراعة / Intelligence الذكاء / Endurance التحمّل / Health الصحة / Level المستوى /
  Experience الخبرة / Skill points نقاط المهارة / Trait سمة
- Money: coins, gold → قطع ذهبية / ذهب.

## 10. Fixed decisions
- Length units stay as in the English world: feet → أقدام، miles → أميال، inches → بوصات. Never convert to metres.
- Difficulty names: استرخاء، عادي، صعب، عذاب.
- Ward (an Avernum army rank before a name: Ward Sylow) = الآمر (الآمر سايلو). Not a prison warden.
- Message labels such as "Open Door:" → "فتح الباب: " (colon, space).
- The surface password Kro, Bas, Eng, Kai stays in Latin letters: «Kro»; spoken together «Kro Bas Eng Kai».
- 'Disaster' → كارثة; 'Icarus' → إيكاروس (the party's answer: «إيكاروس.»); 'Ankh' → عنخ.
- Members of the spider clan call themselves "Spider": as a name عنكبوت (no ال), as a species العنكبوت.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → «معي الكتاب.» (تعطونها إياه.)
- Skill Dual Wielding → القتال بسلاحين; equipment label 'Dual Wield' → سلاحان.
- The credits list of people keeps the names as they are.
- Archmage Erika: haughty, sardonic authority toward the party; the party addresses her as أنتِ with سيدتي when polite.
- Party templates and classes: Soldier جندي، Berserker محارب مسعور، Priest كاهن، Sorcerer مشعوذ، Rogue لص، Archer رامي سهام، Rebel متمرد، Hedge Wizard ساحر ريفي، Shaman شامان.
- Fame titles: Loathed مكروه، Anonymous مغمور، Recognized معروف الوجه، Beloved حبيب الجميع، Worshipped معبود، Legendary أسطوري، True Hero بطل حقيقي.
- Triad (the three mages) → الثلاثي (not الثالوث, which suggests the Christian Trinity).
- Core glossary anchors (trans/gloss_out_ar/core.json) win over this sheet where they differ.
- The party's "Tell me more." → «أخبرنا المزيد.» (man) / «أخبرينا المزيد.» (woman).

## 11. Names decided in the pilot (use exactly)
Thairl ثيرل، Andrew أندرو (title "the Greeter" → المرحب)، Tor تور، Lagran لاغران، Varan فاران، Dunbar دنبار،
Janice جانيس، Acacia أكاسيا، Diane ديان، Warrick واريك، Brissa بريسا، Duvno دوفنو، Seal of Avernum ختم أفيرنوم،
Spiderweb Software (Latin letters)، Autosave الحفظ التلقائي، teleportation pylons أعمدة الانتقال الآني.
Plural nouns from the glossary change case as Arabic grammar needs (الأفيرنيون / الأفيرنيين); the checker may warn, that is fine.
"(Say nothing.)" → (الصمت.)
