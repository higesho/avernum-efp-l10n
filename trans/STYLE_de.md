# Avernum: Escape From the Pit — German style sheet (de-DE)

A dark-fantasy RPG. A party of four adventurers has been exiled to Avernum, a vast underground
world ruled by a cruel Empire on the surface. Write German that reads like a well-localized German
PC RPG: natural, idiomatic, never word-for-word. Do not add or drop meaning.
Spelling: current official rules (Duden, 2024 edition): ß after a long vowel or diphthong (groß,
Straße, weiß), ss after a short one (dass, muss, Fluss). Variant: Germany (de-DE).

## 1. Address and register by text type
| Type | How to recognize it | German |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | Present tense, like the English. The party is **ihr** (plural, lowercase): "Ihr betretet eine dunkle Höhle." "Eine Spinne starrt euch an." Often no subject is needed ("Hier liegt ein Skelett."). Never Sie, never du in narration. |
| NPC speech | the parts of the English between `_ ... _` | in „ “ (section 3). Address form by speaker → party (section 2). |
| Party lines (choices) | `question` | in „ “ when the English uses `_..._` (almost always). The party speaks as a group: **wir/uns**. Address the listener with the form section 2 fixes for that pair. |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | No quotes; a bare infinitive: Gehen. / Angreifen. / Den Hebel ziehen. Drop object pronouns (Take it. → Nehmen. Pay them. → Bezahlen.): a capitalized "Sie"/"Es" at the start reads as an address. In parentheses a narration sentence: (Ihr gebt es ihr.) |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is |
| Instructions, help, tutorial | English wholly in ( ), `textdocs`, `texthints`, tutorial text | address the player with **du** (lowercase): "Drücke die Taste J, um das Tagebuch zu öffnen." Never Sie. |
| Names: quests, achievements, items, places | short name-only strings | noun phrase, German capitalization, no final "." |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's own voice (a soldier's note is curt, a decree formal) |

English "you" in dialogue is nearly always the whole party (plural). Singular du only when the
English clearly speaks to one person.

## 2. Address forms between NPCs and the party (**decide per speaker and keep it**)
| Form | Use for |
|---|---|
| **Ihr / Euch / Euer** (capitalized, the older polite address; verbs in 2nd person plural: "Habt Ihr…", "Ich danke Euch.") | the respectful default of this medieval-fantasy world: officials, officers, merchants, priests, nobles, polite townsfolk speaking to the party |
| **ihr / euch / euer** (lowercase plural) | soldiers among comrades, rough but friendly folk, children, people who know the party well, bandits, monsters, villains, haughty archmages |
| **du** | only one listener and an informal speaker |
| Sie | **never** (modern office register; wrong for this setting) |

- The party answers with Ihr/Euch to kings, officials, elders, priests and polite strangers, and with
  du/ihr to enemies, criminals, monsters, children and anyone who speaks ihr/du to them.
- One form per speaker → listener pair, in every verb, pronoun and possessive. Mixing Ihr and ihr
  (or Ihr and Sie) within one speaker is the most common mistake: do not.
- Kings and the Emperor speak of themselves with "Wir" only if the English uses "we" for himself;
  otherwise "ich". Demons and great dragons: authoritative, archaic word choice, ihr to the party.
- Slithzerikai (lizard men): stiff, formal, hissing ("Sssie", "sssoll") only where the English hisses.
- Goblins, ogres, trolls: broken German **only when the English is broken**.

## 3. Symbols and format (**must**)
- Speech `_text_` → „text“ (U+201E … U+201C). Quote inside a quote → ‚text‘ (U+201A … U+2018).
  Never leave `_` in the translation. Never use ” (U+201D), « » or straight " in a translation.
- Ellipsis: … (U+2026) or "..." — no space before it when a word is cut off.
- Dash: – (en dash, U+2013) with spaces as a Gedankenstrich.
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Never use `"` or `\` in a translation (they break the script syntax).
- Numbers: German decimal comma only if the English has a decimal point in running text; leave
  game-formatted numbers alone. A space between number and unit: 10 Fuß, 100 Goldmünzen.
- Characters available: ASCII, ä ö ü Ä Ö Ü ß, é è ê à â ç ë ï î ô û ñ É È, „ “ ‚ ‘ ’ – — … « » ° §.
  No capital ẞ: in capitals write SS. Anything else is rejected by the checker.

## 4. Runtime-joined text
- `print_named_str`: the game shows "<name> <your text>" (a name without article, e.g. "Goblin",
  "Aldous"). Write the predicate so that the result is a sentence: `doesn't respond.` → `antwortet nicht.`,
  `splits in two!` → `teilt sich in zwei Hälften!` The name is nominative, singular, third person.
- Units with a `code` field are pieces joined with values: read `code` and make the joined result
  natural. Where German grammar would need an article or case ending the code cannot give, rephrase
  ("Gegenstand: %s" only as a last resort).

## 5. Length limits (one character = one byte; ä ö ü ß count 1)
| Kind | Limit |
|---|---|
| any one string | 510 characters; with `max`, keep it within the limit the checker gives |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 characters |
| `it_name` | 25 characters |
| `give_char_text_bubble` | 39 characters |
| `print_named_str` | 230 characters |
German is longer than English: in tight fields choose the shorter natural wording or a compound
(Eisenschwert, Heiltrank), never cut a word or name in half. Accepted abbreviations: Max., Min., St. (Stufe).
When a titled name does not fit a name field (`cr_name` etc.: Bürgermeister Jonathan = 22), drop the title in that
field only (Jonathan); never abbreviate titles (no Bgm.). In running text always write the full title.

## 6. Grammar points
- Every noun capitalized, including nominalized verbs and adjectives (das Speichern, etwas Neues).
- Compounds are written as one word or with a hyphen, never split: Eisenschwert, Feuerpfeil,
  Höhlen-Fledermaus only if unwieldy. Never "Eisen Schwert".
- Genitive -s without apostrophe: Ericas Turm, Garzahds Notizen; names ending in s/x/z take an
  apostrophe (Sulfras' Turm) or "der Turm von Sulfras".
- "it" → er/sie/es by the German noun's gender (der Schild → er, die Axt → sie, das Schwert → es).
- Correct case after prepositions (mit dem Schwert, wegen des Sturms) and adjective endings.
- Characters keep the gender the original gives them. Generic masculine where German uses it (Händler,
  Wachen). No gender star, no neutral rewording.
- False friends: actually ≠ aktuell (eigentlich, tatsächlich), become ≠ bekommen (werden), eventually ≠ eventuell
  (schließlich), sensible ≠ sensibel (vernünftig), gift ≠ Gift (Geschenk). "Sinn machen" → "Sinn ergeben".
- Avoid translationese: stacked genitives, "Ich bin fertig mit…", English word order, English Title Case.

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly**, also in inflected forms (des Goblins, die Goblins).
- Keep English personal and place names as they are (Avernum, Formello, Aldous, Erika, Garzahd, Hawthorne).
  Translate meaningful names (Great Cave → Große Höhle, Tower of Magi → Turm der Magier, Spider Lord → Spinnenfürst).
- Titles before the name as in German: Mayor Evelyn → Bürgermeisterin Evelyn, Captain Johnson →
  Hauptmann Johnson, King Micah → König Micah, Emperor Hawthorne → Kaiser Hawthorne, Archmage Erika → Erzmagierin Erika.
- Fort X → Fort X (das Fort, des Forts): Fort Avernum, Fort Dranlon.
- Mage = Magier/Magierin, Priest = Priester/Priesterin, mage spells = Magierzauber, priest spells = Priestergebete.

## 8. Common vocabulary (use when the glossary has no entry)
- Roles: Soldier Soldat / Warrior Krieger / Berserker Berserker / Rebel Rebell / Sorcerer Zauberer / Mage Magier /
  Priest Priester / Shaman Schamane / Rogue Schurke / Archer Bogenschütze / Guard Wache / Captain Hauptmann /
  Mayor Bürgermeister / Merchant Händler / Smith Schmied / Bandit Bandit / Cultist Kultist / Archmage Erzmagier /
  Hedge Wizard Heckenzauberer
- Peoples and monsters: Goblin Goblin / Ogre Oger / Troll Troll / Giant Riese / Slith Slith (pl. Slith) /
  Slithzerikai Slithzerikai / Nephil Nephil (pl. Nephilim) / Nepharim Nepharim / Vahnatai Vahnatai / Human Mensch /
  Basilisk Basilisk / Drake Lindwurm (Avernum's drakes are lesser kin of dragons) / Dragon Drache /
  Imp Imp / Demon Dämon / Golem Golem / Skeleton Skelett / Zombie Zombie / Ghoul Ghul / Ghost Geist / Shade Schatten /
  Wraith Gespenst / Spirit Geist / Elemental Elementar / Bat Fledermaus / Rat Ratte / Lizard Echse / Spider Spinne /
  Beetle Käfer / Roach Schabe / Slime Schleim / Fungus Pilz / Worm Wurm / Serpent Schlange / Wolf Wolf / Bear Bär /
  Cow Kuh / Hatchling Jungtier / Lord Fürst / Queen Königin / King König
- Weapons: Sword Schwert / Broadsword Breitschwert / Dagger Dolch / Knife Messer / Spear Speer / Halberd Hellebarde /
  Mace Streitkolben / Axe Axt / Hammer Hammer / Staff Stab / Wand Zauberstab / Rod Stab / Bow Bogen / Arrows Pfeile /
  Javelins Wurfspeere / Darts Wurfpfeile / Razordisks Klingenscheiben
- Armour, jewellery: Armor Rüstung / Chain Mail Kettenhemd / Breastplate Brustpanzer / Plate Plattenpanzer
  (in armour names; a plain household Plate is Teller) / Robes Robe / Cloak Umhang / Shield Schild (der) /
  Buckler Faustschild / Helm Helm / Cap Kappe / Boots Stiefel / Gauntlets Panzerhandschuhe / Gloves Handschuhe /
  Belt Gürtel / Ring Ring / Amulet Amulett / Necklace Halskette / Bracelet Armreif / Band Armband / Pendant Anhänger / Charm Talisman
- Places: portal Portal / pylon Pylon / Cave Höhle / Tunnel Tunnel / Gate Tor / Tower Turm / Castle Burg (the
  Castle of Avernum: das Schloss) / Pit Grube / Pub Kneipe / Inn Gasthaus / Tavern Taverne
- Consumables, materials: Potion Trank / Elixir Elixier / Brew Gebräu / Herbs Kräuter / Scroll Schriftrolle /
  Crystal Kristall / Gem Edelstein / Pelt Fell / Skin Haut / Fang Fangzahn / Ichor Ichor / Key Schlüssel / Book Buch /
  Spellbook Zauberbuch / Note Notiz / Letter Brief
- Modifiers: Iron Eisen- / Steel Stahl- / Bronze Bronze- / Silver Silber- / Gold Gold- / Mithral Mithral- /
  Magic magisch / Enchanted verzaubert / Blessed gesegnet / Cursed verflucht / Fine fein / Rusty rostig /
  Giant, Huge Riesen- / Minor kleiner / Major großer
- Money: coins, gold → Goldmünzen / Gold (digits stay digits).
- Stats: Strength Stärke / Dexterity Geschick / Intelligence Intelligenz / Endurance Ausdauer / Health Gesundheit /
  Spell Energy Zauberenergie / Level Stufe / Experience Erfahrung / Skill points Fertigkeitspunkte / Trait Eigenschaft

## 9. Fixed decisions
- Length units stay as in the English world: feet → Fuß, miles → Meilen, inches → Zoll. Never convert to metres.
- Difficulty names: Entspannt, Normal, Schwer, Qual.
- Ward (an Avernum army rank, after which a name follows: Ward Sylow) = Vogt (Vogt Sylow). Not a prison warden.
- Message labels such as "Open Door:" → "Tür öffnen: " (colon and one space).
- The four-syllable password to the surface Kro, Bas, Eng, Kai stays in Latin letters in ‚ ‘: ‚Kro‘;
  spoken all together ‚Kro Bas Eng Kai‘.
- The password 'Disaster' → ‚Katastrophe‘; 'Icarus' → ‚Ikarus‘ (the party's answer: Ikarus.); 'Ankh' → ‚Ankh‘.
- Members of the spider clan all call themselves "Spider": as a name or address Spinne (ohne Artikel), as a species Spinne.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → „Ich habe das Buch.“ (Ihr gebt es ihr.)
- Skill Dual Wielding → Beidhändiger Kampf; the equipment label 'Dual Wield' → Beidhändig.
- The credits list of people keeps the names as they are.
- Archmage Erika speaks with haughty, sardonic authority: lowercase ihr/euch to the party, never Ihr.
  The party answers her with Ihr/Euch.
- The party's "Tell me more." → „Erzählt mehr.“ (Ihr-listener) / „Erzähl mehr.“ (du-listener).
