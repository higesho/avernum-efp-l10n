# Avernum: Escape From the Pit — Hindi style sheet (standard Hindi, Devanagari)

A dark-fantasy RPG. A party of four adventurers has been exiled to Avernum, a vast underground
world ruled by a cruel Empire on the surface. Write standard Hindi (मानक हिंदी) that reads like a
well-localized Hindi PC RPG: natural, idiomatic, never word-for-word. Do not add or drop meaning.
The skill guide behind these rules: game-localization skill, references/target/hi/guide.md.

Register: everyday standard Hindi, the Hindi of good novels and dubbed films. Use Sanskritized words
for formal, archaic, royal or priestly voices; Persian/Urdu-origin everyday words (वक़्त, ख़तरा, शुक्रिया)
are fine in ordinary speech. No Hinglish and no English filler (ओके, सॉरी, प्लीज़) in this fantasy world.
The game draws Devanagari shaped (conjuncts, reph, ि before its consonant): type text normally.

## 1. Address and register by text type
| Type | How to recognize it | Hindi |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | Present tense like the English. The party (four people) is **आप**, masculine plural agreement (the mixed group): “आप एक अँधेरी गुफा में पहुँचते हैं।” “एक मकड़ी आपको घूर रही है।” Often no "you" is needed (“यहाँ एक कंकाल पड़ा है।”). |
| NPC speech | the parts of the English between `_ ... _` | in “ ” (section 3). An NPC speaks to the party in the **plural**: **आप** (polite: officials, merchants, strangers, servants) or **तुम** (rough, familiar, superior: soldiers, bandits, haughty mages); **तू** only for open contempt from a single villain or a beast-like speaker. Decide per speaker and keep it. |
| Party lines (choices) | `question` | in “ ” when the English uses `_..._` (almost always). The party speaks as a group: **हम** with masculine plural verbs (“हम कुछ ख़रीदना चाहते हैं।”). Address the listener with **आप** (default) or **तुम** (children, rough enemies, people the party despises), as the speaker sheet says. |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | No quotes; a verbal noun phrase: “चले जाना।” “हमला करना।” “लीवर खींचना।” In parentheses a narration sentence: (आप उसे वह दे देते हैं।) |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is |
| Instructions, help, tutorial | English wholly in ( ), `textdocs`, `texthints`, tutorial text | address the player with **आप** and the polite imperative in -ें / -इए: “डायरी खोलने के लिए J दबाएँ।” “यहाँ क्लिक करें।” Never -ो. |
| Names: quests, achievements, items, places | short name-only strings | noun phrase, no final । |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's own voice (a soldier's note is curt, a decree formal and Sanskritized) |

English "you" in dialogue is nearly always the whole party: आप / तुम (plural agreement). Singular only when the
English clearly speaks to one person.

## 2. Speakers (**decide per speaker and keep it**)
- Record in `_voices` for every speaker: **gender** (or "unknown"), how they address the party (आप / तुम / तू),
  tone (formal, curt, rough, haughty), personality, and how the party addresses them (आप or तुम, plus any title:
  श्रीमान, महोदया, सरदार, महाराज).
- Gender shows on verbs and adjectives: a woman says “मैं थक गई हूँ।”, a man “मैं थक गया हूँ।”. The party (group)
  always speaks masculine plural (“हम आए हैं।”). Mixing forms for the same speaker is the most common mistake: do not.
- Respected third persons and kings take honorific plural (“राजा आ गए हैं।”); despised ones singular.
- Kings and the Emperor say मैं unless the English uses the royal "we" (then हम). Demons and great dragons:
  authoritative, Sanskritized, archaic words (“हे नश्वर प्राणियो!”).
- Slithzerikai (lizard men): stiff and formal; hiss only where the English hisses, by repeating स (स्स्सहाँ).
- Goblins, ogres, trolls: broken Hindi (wrong agreement, missing postpositions) **only when the English is broken**.
- Characters keep the gender the original gives them. Never write slash forms (गया/गई) and never rewrite into
  gender-neutral wording.

## 3. Symbols and format (**must**)
- Speech `_text_` → “text”. Quote inside a quote → ‘text’. Never leave `_` in the translation. Never use straight " or \.
- Sentence end: **।** (danda, U+0964). ? ! : as usual. **No space before** any punctuation, one space after.
  Never a "." at the end of a Hindi sentence; "." only in abbreviations and numbers. Never `|` as a danda.
- Ellipsis: … (U+2026). Dash: – or — with spaces.
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Digits: Western 0-9 (never ०-९). A space between number and noun: 10 फ़ुट, 100 सोने के सिक्के.
- Nukta: ड़ ढ़ always (पढ़ना, बड़ा); ज़ फ़ in Persian and English loans (ज़िंदगी, फ़ौज, ज़हर); क़ ख़ ग़ only in fixed words (ख़तरा, क़िला).
- Nasals: ँ where nothing rises above the headline (हाँ, जाएँ, आँख), ं where a sign does (में, हैं, नहीं).
  Anusvara before a consonant: हिंदी, संबंध (not हिन्दी).
- Characters available: ASCII, Devanagari letters and signs, । ॥ ॰, “ ” ‘ ’ … – —. Not available: Devanagari
  digits, ॐ, Vedic accents, « », any other script.

## 4. Runtime-joined text
- `print_named_str`: the game shows "<name> <your text>" (a name like "गोबलिन" or "Aldous"). Write the predicate so
  that the result is a sentence with the name as subject and **no gendered verb**, because the name may be male
  or female: use ने + transitive perfective, को constructions, nouns or the present tense:
  `doesn't respond.` → `कोई जवाब नहीं देता।` is gendered (देता/देती): prefer `की ओर से कोई जवाब नहीं आता।`;
  `splits in two!` → `दो टुकड़ों में बँट जाता है!` → better `के दो टुकड़े हो जाते हैं!`.
  When nothing invariant works, use the masculine singular.
- Units with a `code` field are pieces joined with values: read `code` and make the joined result natural.
  Hindi word order (verb last) often needs a label form (“लक्ष्य: %s”) when the pieces cannot be reordered.
- Numbers joined at run time ("You find %d gold.") cannot change the noun with the count: use a form that works
  for any number (“आपको %d सोने के सिक्के मिलते हैं।”, or “सोना मिला: %d”).
- Possessives agree with the possessed noun (का / की / के): `%s's sword` → `%s की तलवार`, `%s's shield` → `%s की ढाल`.

## 5. Length limits (bytes: **one byte per Devanagari code point**, so a conjunct like क्ष counts 3; ASCII 1)
| Kind | Limit |
|---|---|
| any one string | 510 bytes; with `max`, keep within the limit the checker gives |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 bytes (about 15-17 letters with signs) |
| `it_name` | 25 bytes |
| `give_char_text_bubble` | 39 bytes |
| `print_named_str` | 230 bytes |
In tight name fields choose the shortest natural wording (इलाज की दवा, not घावों को भरने वाली औषधि). Never cut a word.
When a titled name does not fit, drop the title in that field only; in running text always write the full title.

## 6. Grammar
- Postpositions after nouns put them in the oblique: लड़का → लड़के को, गुफा → गुफ़ाओं में (plural -ओं).
- का / की / के agree with the possessed noun: राजा की तलवार, राजा का भाला, राजा के जूते.
- ने with transitive perfective verbs: the verb agrees with the object (“उसने तलवार उठाई।”).
- Word order SOV, modifiers before the noun: Sword of Fire → आग की तलवार, Long Sword → लंबी तलवार.
- Avoid translationese: passives with द्वारा for every English passive, "जो कि" chains, English word order,
  literal idioms. Prefer active verbs and natural connectors (फिर, लेकिन, क्योंकि, तभी).

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly**, inflected as Hindi needs (किला → किले में).
- Transliterate personal and place names by sound, one spelling per name: ऑ for the vowel in "hot", ज़ for z, फ़ for f,
  ट ड for English t d, थ for th, व for v and w. Anchors: Avernum अवर्नम, Hawthorne हॉथॉर्न, Erika एरिका,
  Micah माइका, Garzahd गार्ज़ाद, Formello फ़ॉर्मेलो, Silvar सिल्वार.
  Avoid spellings that turn a name into a real word of religion: Dharmon → डार्मन (not धर्मोन).
- Translate meaningful names (Great Cave → महागुफा, Tower of Magi → जादूगरों की मीनार, Spider Lord → मकड़ियों का सरदार).
- Fort X → X क़िला (अवर्नम क़िला, ड्रानलोन क़िला).
- Party names (Aldous etc.) and names the player types stay in Latin letters as the game gives them.

## 8. Religion, caste and fictional faiths (**must**)
The game has invented faiths (slith gods and goddesses, a sun cult, "holy Chance", the god of the hunt Carrunos,
shrines, priests, prayers). Translate them faithfully; nothing is cut or softened.
- Gods: देवता (plural देवता, oblique देवताओं), goddess देवी, pantheon देवमंडल, a single god: its name or "the god" देवता.
  **Never** भगवान, ईश्वर, परमेश्वर, परमात्मा, प्रभु, ख़ुदा, अल्लाह for any god of this game.
- **No real deities or sacred formulae**: no राम, शिव, कृष्ण, दुर्गा, गणेश… and no compounds like सूर्यदेव, यमराज:
  write सूर्य का देवता, मृत्यु का देवता. No ॐ, जय श्री…, राम राम, हे राम, तथास्तु, हर हर महादेव.
  "Thank the gods" → देवताओं का शुक्र है; "By the gods!" → देवताओं की सौगंध!; "Oh gods!" → हे देवताओ!;
  "gods willing" → देवताओं ने चाहा तो; "Good heavens!" → बाप रे!; "gods-forsaken" → देवताओं का त्यागा हुआ / वीरान;
  "Gods know" → कौन जाने; "Rest in peace" → उसकी आत्मा को शांति मिले.
- Ritual words that are fine: प्रार्थना, उपासना, आराधना, पूजा करना, मंदिर, वेदी, मूर्ति, बलि, भेंट, चढ़ावा, आशीर्वाद, श्राप,
  भविष्यवाणी, पवित्र, स्वर्ग, नरक, आत्मा, पाप, मठ, संत, पुजारी / पुजारिन, पंथ (cult), पंथी (cultist).
  **Not** Hindu-specific words for these faiths: आरती, प्रसाद, यज्ञ, हवन, व्रत (use उपवास), पुरोहित, पंडित, ऋषि, मोक्ष.
  मंत्र only for a magic spell's words, not for prayer. Christian/Muslim/Sikh words (चर्च, पादरी, मस्जिद, आमीन) never:
  "Church of the All-Knowing Goodness" → सर्वज्ञ शुभता का पंथ.
- Creatures: demon दानव, imp छोटा दानव, devil शैतान, monster राक्षस, ghost भूत, ghoul पिशाच, wraith प्रेत, spirit आत्मा,
  undead जीवित मुर्दे (never अमृत), dragon ड्रैगन, angel देवदूत. Never असुर, किन्नर, अप्सरा, म्लेच्छ, नाग (for serpents: सर्प, साँप).
- **Caste**: never render fictional classes, ranks, outcasts or slaves with caste words (ब्राह्मण, क्षत्रिय, वैश्य, शूद्र,
  दलित, अछूत, हरिजन, जाति, वर्ण, जनजाति, आदिवासी). Use वर्ग (class), दर्जा (rank), बहिष्कृत (outcast), ग़ुलाम / दास (slave),
  कुलीन (noble), आम लोग (commoners), कबीला (tribe), प्रजाति (race/species: elves, sliths).
- Insults for fictional peoples: make a new insult from the meaning (lizard-face → छिपकली-मुँहा), never a real caste,
  community or region slur; barbarian is बर्बर.
- Meat, beef, alcohol and gambling stay as written: ale → बियर / शराब, wine → मदिरा / शराब, tavern → शराबख़ाना / मधुशाला,
  inn → सराय, drunk → नशे में धुत; beef → बीफ़ (गाय का मांस where the animal is stressed); dice → पासे, gambling hall → जुआघर.

## 9. Common vocabulary (use when the glossary has no entry)
- Roles: Soldier सैनिक / Warrior योद्धा / Rebel विद्रोही / Sorcerer मायावी / Mage जादूगर / Priest पुजारी / Shaman ओझा /
  Rogue धूर्त / Archer तीरंदाज़ / Guard पहरेदार / Captain कप्तान / Commander सेनापति / Mayor महापौर / Merchant व्यापारी /
  Smith लोहार / Bandit डाकू / Archmage महाजादूगर
- Peoples and monsters: Goblin गोबलिन / Ogre ओगर / Troll ट्रोल / Giant भीमकाय / Slith स्लिथ / Nephil नेफ़िल (pl. नेफ़िलिम) /
  Vahnatai वानाताई / Human मनुष्य / Basilisk बेसिलिस्क / Dragon ड्रैगन / Drake ड्रेक / Golem गोलेम / Skeleton कंकाल /
  Zombie ज़ॉम्बी / Ghoul पिशाच / Ghost भूत / Wraith प्रेत / Spirit आत्मा / Elemental तत्व-आत्मा / Bat चमगादड़ / Rat चूहा /
  Lizard छिपकली / Spider मकड़ी / Beetle भृंग / Slime लिजलिजा / Fungus फफूँद / Worm कीड़ा / Serpent सर्प / Wolf भेड़िया / Bear भालू
- Weapons: Sword तलवार / Broadsword चौड़ी तलवार / Dagger खंजर / Spear भाला / Halberd फरसा / Mace गदा / Axe कुल्हाड़ी /
  Hammer हथौड़ा / Staff लाठी / Wand छड़ी / Bow धनुष / Arrows तीर / Javelins बरछियाँ / Darts कटार-तीर
- Armour, jewellery: Armor कवच / Chain Mail ज़िरह-बख़्तर / Breastplate सीनाबंद / Robes चोगा / Cloak लबादा / Shield ढाल /
  Helm टोप / Boots जूते / Gauntlets दस्ताने / Belt पेटी / Ring अँगूठी / Amulet ताबीज़ / Necklace हार / Bracelet कंगन
- Places: portal जादुई द्वार / Cave गुफा / Tunnel सुरंग / Gate फाटक / Tower मीनार / Castle महल (the Castle: महल) /
  Pit गड्ढा (the great chasm: खाई) / Tavern शराबख़ाना / Inn सराय
- Consumables: Potion दवा / Elixir अर्क / Herbs जड़ी-बूटियाँ / Scroll चर्मपत्र / Crystal स्फटिक /
  Gem रत्न / Pelt खाल / Fang दाँत / Key चाबी / Book किताब / Spellbook मंत्र-पुस्तक / Note पर्ची / Letter चिट्ठी
- Magic: spell मंत्र / mage spells जादूगरी मंत्र / priest spells पुजारी मंत्र / Spell Energy जादुई ऊर्जा
- Stats: Strength शक्ति / Dexterity फुर्ती / Intelligence बुद्धि / Endurance सहनशक्ति / Health स्वास्थ्य / Level लेवल /
  Experience अनुभव / Skill points कौशल अंक / Trait गुण
- Money: coins, gold → सोने के सिक्के / सोना.

## 10. Fixed decisions
- Length units stay as in the English world: feet → फ़ुट, miles → मील, inches → इंच. Never convert to metres.
- Difficulty names: आरामदेह, सामान्य, कठिन, यातना.
- the underworld (Avernum's cave world, very common in text) = भूमिगत संसार (भूमिगत संसार में, भूमिगत संसार के लोग). **Never पाताल / अधोलोक** (Hindu cosmology; the checker rejects them). Short alternatives in running text: नीचे की दुनिया, गुफाओं की दुनिया.
- Ward (an Avernum army rank before a name: Ward Sylow) = रक्षपाल (रक्षपाल सायलो). Not a prison warden.
- Message labels such as "Open Door:" → "दरवाज़ा खोलें: " (colon, space).
- The surface password Kro, Bas, Eng, Kai stays in Latin letters: “Kro”; spoken together “Kro Bas Eng Kai”.
- 'Disaster' → विपदा; 'Icarus' → इकेरस (the party's answer: “इकेरस।”); 'Ankh' → अंख.
- Members of the spider clan call themselves "Spider": as a name मकड़ी (capitalized idea, no article), as a species मकड़ी.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → “किताब हमारे पास है।” (आप उसे दे देते हैं।)
- Skill Dual Wielding → दो हथियारों से लड़ना; equipment label 'Dual Wield' → दो हथियार.
- The credits list of people keeps the names as they are.
- Archmage Erika: haughty, sardonic authority; she addresses the party as तुम; the party addresses her as आप.
- Party templates and classes: Soldier सैनिक, Berserker उन्मादी योद्धा, Priest पुजारी, Sorcerer मायावी, Rogue धूर्त,
  Archer तीरंदाज़, Rebel विद्रोही, Hedge Wizard गँवई जादूगर, Shaman ओझा.
- Fame titles: Loathed घृणित, Anonymous गुमनाम, Recognized जाना-पहचाना, Beloved सबका प्यारा, Worshipped पूजित, Legendary महान, True Hero सच्चा नायक.
- Triad (the three mages) → त्रिगुट (never त्रिमूर्ति, the Hindu trinity).
- The Empire → साम्राज्य; Emperor → सम्राट; Empire soldiers → शाही सैनिक.
- Potions: Healing Potion इलाज की दवा; Energy Potion ऊर्जा की दवा. Elixir → अर्क (never अमृत). Scroll → चर्मपत्र.
- Core glossary anchors (trans/gloss_out_hi/core.json) win over this sheet where they differ.
- The party's "Tell me more." → “और बताइए।” (आप) / “और बताओ।” (तुम).
- "(Say nothing.)" → (आप चुप रहते हैं।)
