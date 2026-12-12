# Avernum: Escape From the Pit — French style sheet (fr-FR)

A dark-fantasy RPG. A party of four adventurers has been exiled to Avernum, a vast underground
world ruled by a cruel Empire on the surface. Write French that reads like a well-localized French
PC RPG: natural, idiomatic, never word-for-word. Do not add or drop meaning.
Spelling: traditional spelling (not the 1990 rectifications): paraître, entraîner, événement.
Variant: France (fr-FR). Accented capitals always (État, À l'aide, ÉPÉE).

## 1. Address and register by text type
| Type | How to recognize it | French |
|---|---|---|
| Narration, descriptions | `text`, `lib`, `print_str*`, quest descriptions | Present tense, like the English. The party is **vous**: « Vous entrez dans une sombre caverne. » "Une araignée vous fixe." Often no subject is needed ("Un squelette gît ici."). |
| NPC speech | the parts of the English between `_ ... _` | in « » (section 3). The party is four people: an NPC speaking to the party says **vous** (plural). |
| Party lines (choices) | `question` | in « » when the English uses `_..._` (almost always). The party speaks as a group: **nous**. Address the listener with the form section 2 fixes for that pair (vous or tu). |
| Action choices | the party does something ("Leave.", "Attack.", "(Give it to her.)") | No quotes; a bare infinitive: Partir. / Attaquer. / Tirer le levier. Pronouns go before the infinitive (Take it. → Le prendre. Pay them. → Les payer.). In parentheses a narration sentence: (Vous le lui donnez.) |
| Topic-only choices | the English is a noun ("Andrew") | the noun as it is |
| Instructions, help, tutorial | English wholly in ( ), `textdocs`, `texthints`, tutorial text | address the player with **vous**: « Appuyez sur J pour ouvrir le journal. » Imperative in vous form. Never tu. |
| Names: quests, achievements, items, places | short name-only strings | noun phrase, French capitalization (section 6), no final "." |
| Floating text over a character | `give_char_text_bubble` | short spoken words, no quotes |
| Books, notes, letters, signs | inside `lib`/`text` | the writer's own voice (a soldier's note is curt, a decree formal) |

English "you" in dialogue is nearly always the whole party: vous. Singular tu only when the English clearly
speaks to one person and the speaker is informal toward them.

## 2. Address forms (**decide per speaker and keep it**)
- **NPC → party**: always **vous** (it is plural). What differs between speakers is the tone: formal, curt,
  rough, haughty. Write the tone in `_voices`.
- **NPC → one party member** (rare, only when the English clearly singles one out): vous for polite
  speakers, tu for rough, familiar or hostile ones.
- **Party → NPC**: **vous** by default (officials, officers, merchants, priests, nobles, elders, polite strangers,
  anyone met for the first time). **tu** to children, close friends who speak tu, criminals, monsters, villains and
  enemies the party despises. Decide once per NPC and keep it in every verb, pronoun and possessive
  (vous/votre/vos vs tu/ton/ta/tes). Mixing vous and tu toward the same NPC is the most common mistake: do not.
- Kings and the Emperor say "je" unless the English uses "we" for himself ("nous" of majesty).
  Demons and great dragons: authoritative, archaic word choice.
- Slithzerikai (lizard men): stiff, formal, hissing ("Sssssi", "sssoyez") only where the English hisses.
- Goblins, ogres, trolls: broken French **only when the English is broken**.

## 3. Symbols and format (**must**)
- Speech `_text_` → « text » with a space after « and before ». Quote inside a quote → “text” (no spaces).
  Never leave `_` in the translation. Never use straight " or „ ‚.
- A space before ! ? ; : (and inside « »). Write a normal space: the game keeps these marks on the same line.
  No space before , . … ) and after (.
- Apostrophe: ’ (or '). Elision is mandatory (l’épée, d’Erika, qu’il, jusqu’à, s’il).
- Ellipsis: … (U+2026) or "...". A word cut off: "Je ne…".
- Dash: – (en dash) or — with spaces for an aside. Dialogue inside a book can use « » or —.
- `|` (forced line break): same number, same relative positions as in the English.
- Keep a leading `$` (heading marker).
- Keep the English **leading and trailing spaces exactly** ("  is wounded." is a piece joined to other text).
- Never use `"` or `\` in a translation (they break the script syntax).
- Numbers: decimal comma only if the English has a decimal point in running text; leave game-formatted numbers alone.
  A space between number and unit: 10 pieds, 100 pièces d’or.
- Characters available: ASCII, é è ê ë à â ä ç î ï ô ö ù û ü ÿ œ æ and their capitals (É È Ê Ë À Â Ç Î Ï Ô Ù Û Œ Æ),
  « » “ ” ‘ ’ … – — ° §. Anything else is rejected by the checker.

## 4. Runtime-joined text
- `print_named_str`: the game shows "<name> <your text>" (a name without article, e.g. "Gobelin", "Aldous").
  Write the predicate so that the result is a sentence: `doesn't respond.` → `ne répond pas.`,
  `splits in two!` → `se divise en deux !` The name is the subject, singular, third person.
- The name can be male or female: **avoid words that agree with it** (blessé/blessée, mort/morte, prêt/prête).
  Use a verb or a noun instead: `is wounded.` → `subit une blessure.`, `is dead.` → `succombe.`,
  `is ready.` → `se tient prêt` only as a last resort (masculine).
- Units with a `code` field are pieces joined with values: read `code` and make the joined result
  natural. Where French grammar would need an article or agreement the code cannot give, rephrase
  ("Objet : %s" only as a last resort).

## 5. Length limits (one character = one byte; é à ç œ count 1)
| Kind | Limit |
|---|---|
| any one string | 510 characters; with `max`, keep it within the limit the checker gives |
| `cr_name`, `set_name`, `set_personality_name`, `ab_name`, `ob_name` | 19 characters |
| `it_name` | 25 characters |
| `give_char_text_bubble` | 39 characters |
| `print_named_str` | 230 characters |
French is longer than English: in tight fields choose the shorter natural wording (Potion de soin, not
Potion de guérison des blessures), never cut a word or name in half. Accepted abbreviations: Niv. (niveau), max., min.
When a titled name does not fit a name field (`cr_name` etc.: Capitaine Johnson = 17 fits; Commandante Rosie = 17 fits),
drop the title in that field only; never abbreviate titles. In running text always write the full title.

## 6. Grammar and capitalization
- Capitalization is French, not English Title Case: only the first word and proper nouns.
  Items, spells, abilities, quests, achievements: Épée large en acier, Soin mineur, Cape de lames, La reine araignée.
  Place names: the specific word and an adjective before it: la Grande Caverne, la Tour des Mages, la Galerie orientale,
  le Château. Peoples as nouns capitalized (les Avernites, un Slith), as adjectives lowercase (la cuisine avernite).
- Titles before a name are lowercase in running text: le roi Micah, l’empereur Hawthorne, le capitaine Johnson,
  l’archimage Erika, la maire Evelyn. At the start of a sentence or alone in a name field: Roi Micah, Archimage Erika.
- Agreement: articles, adjectives and past participles agree with the noun's gender and number
  (une épée rouillée, les gobelins morts). "it" → il/elle by the French noun (l’épée → elle, le bouclier → il).
- Contractions and elision: de le → du, à les → aux, de Erika → d’Erika, le Empire → l’Empire. No elision before
  an aspirated h (le héros, la hache, les Haakai) or before a number written in digits.
- Characters keep the gender the original gives them. No inclusive writing (no point médian, no "iel").
  Generic masculine where French uses it (les marchands, les gardes).
- False friends: actually ≠ actuellement (en fait), eventually ≠ éventuellement (finalement), realize ≠ réaliser
  (se rendre compte), library ≠ librairie (bibliothèque), sensible ≠ sensible (raisonnable), support ≠ supporter
  (soutenir), achieve ≠ achever (accomplir), character ≠ caractère (personnage), deception ≠ déception (tromperie).
- Avoid translationese: "faire sens" (→ avoir du sens), English word order, possessives where French uses the
  article (Il lève la main, not sa main), overuse of "nous allons" for simple futures.

## 7. Proper nouns and terms
- **Terms in the job's glossary must be used exactly**, with the article, elision and agreement French needs
  (la Grande Caverne, dans la Grande Caverne, deux gobelins).
- Keep English personal and place names as they are (Avernum, Formello, Aldous, Erika, Garzahd, Hawthorne).
  Translate meaningful names (Great Cave → la Grande Caverne, Tower of Magi → la Tour des Mages,
  Spider Lord → Seigneur araignée).
- Fort X → Fort X (le fort, masculine): Fort Avernum, au Fort Avernum, Fort Dranlon.
- Mage = mage, Priest = prêtre/prêtresse, mage spells = sorts de mage, priest spells = sorts de prêtre.

## 8. Common vocabulary (use when the glossary has no entry)
- Roles: Soldier soldat / Warrior guerrier / Berserker berserker / Rebel rebelle / Sorcerer sorcier / Mage mage /
  Priest prêtre / Shaman chaman / Rogue voleur / Archer archer / Guard garde / Captain capitaine /
  Mayor maire / Merchant marchand / Smith forgeron / Bandit bandit / Cultist cultiste / Archmage archimage /
  Hedge Wizard sorcier de village
- Peoples and monsters: Goblin gobelin / Ogre ogre / Troll troll / Giant géant / Slith Slith (pl. Sliths) /
  Slithzerikai Slithzerikai / Nephil Néphil (pl. Néphilim) / Nepharim Népharim / Vahnatai Vahnatai / Human humain /
  Basilisk basilic / Drake drake (m.; Avernum's drakes are lesser kin of dragons) / Dragon dragon /
  Imp diablotin / Demon démon / Golem golem / Skeleton squelette / Zombie zombie / Ghoul goule / Ghost fantôme /
  Shade ombre / Wraith spectre / Spirit esprit / Elemental élémentaire / Bat chauve-souris / Rat rat / Lizard lézard /
  Spider araignée / Beetle scarabée / Roach cafard / Slime gelée / Fungus champignon / Worm ver / Serpent serpent /
  Wolf loup / Bear ours / Cow vache / Hatchling petit, nouveau-né / Lord seigneur / Queen reine / King roi
- Weapons: Sword épée / Broadsword épée large / Dagger dague / Knife couteau / Spear lance / Halberd hallebarde /
  Mace masse d’armes / Axe hache / Hammer marteau / Staff bâton / Wand baguette / Rod sceptre / Bow arc /
  Arrows flèches / Javelins javelots / Darts fléchettes / Razordisks disques tranchants
- Armour, jewellery: Armor armure / Chain Mail cotte de mailles / Breastplate cuirasse / Plate armure de plates
  (in armour names; a plain household plate is assiette) / Robes robe / Cloak cape / Shield bouclier /
  Buckler targe / Helm heaume / Cap calotte / Boots bottes / Gauntlets gantelets / Gloves gants / Belt ceinture /
  Ring anneau / Amulet amulette / Necklace collier / Bracelet bracelet / Band bracelet / Pendant pendentif / Charm talisman
- Places: portal portail / pylon pylône / Cave caverne (small: grotte) / Tunnel tunnel / Gate porte / Tower tour /
  Castle château (the Castle of Avernum: le Château) / Pit gouffre / Pub taverne / Inn auberge / Tavern taverne
- Consumables, materials: Potion potion / Elixir élixir / Brew breuvage / Herbs herbes / Scroll parchemin /
  Crystal cristal / Gem gemme / Pelt peau / Skin peau / Fang croc / Ichor ichor / Key clé / Book livre /
  Spellbook grimoire / Note note / Letter lettre
- Modifiers (after the noun unless French puts them before): Iron de fer / Steel en acier / Bronze en bronze /
  Silver d’argent / Gold en or / Mithral en mithral / Magic magique / Enchanted enchanté / Blessed béni /
  Cursed maudit / Fine fin, de qualité / Rusty rouillé / Giant, Huge géant / Minor mineur / Major majeur
- Money: coins, gold → pièces d’or / or (digits stay digits).
- Stats: Strength Force / Dexterity Dextérité / Intelligence Intelligence / Endurance Endurance / Health Santé /
  Spell Energy Énergie magique / Level Niveau / Experience Expérience / Skill points Points de compétence / Trait Trait

## 9. Fixed decisions
- Length units stay as in the English world: feet → pieds, miles → milles, inches → pouces. Never convert to metres.
- Difficulty names: Détente, Normal, Difficile, Supplice.
- Ward (an Avernum army rank, after which a name follows: Ward Sylow) = prévôt (le prévôt Sylow). Not a prison warden.
- Message labels such as "Open Door:" → "Ouvrir la porte : " (space, colon, space).
- The four-syllable password to the surface Kro, Bas, Eng, Kai stays in Latin letters: in narration « Kro »,
  inside speech “Kro”; spoken all together “Kro Bas Eng Kai”.
- The password 'Disaster' → Désastre; 'Icarus' → Icare (the party's answer: « Icare. »); 'Ankh' → Ankh.
- Members of the spider clan all call themselves "Spider": as a name or address Araignée (no article), as a species araignée.
- A choice with an action note after the line (_I have the book._ (Give it to her.)) → « J’ai le livre. » (Vous le lui donnez.)
- Skill Dual Wielding → Combat à deux armes; the equipment label 'Dual Wield' → Deux armes.
- The credits list of people keeps the names as they are.
- Archmage Erika speaks with haughty, sardonic authority (vous to the party, curt and cutting). The party says vous to her.
- The party's "Tell me more." → « Dites-nous-en plus. » (vous-listener) / « Dis-nous-en plus. » (tu-listener).
