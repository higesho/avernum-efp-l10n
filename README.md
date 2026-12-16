# Avernum: Escape From the Pit — translation patches

Unofficial fan translations of Spiderweb Software's RPG *Avernum: Escape From the Pit* (Windows, Steam).

| Language | Status | Page | Download |
|---|---|---|---|
| 한국어 (Korean) | 시험판 v0.1.1 (prototype) | [ko/](https://higesho.github.io/avernum-efp-l10n/ko/) | [ko-v0.1.1](https://github.com/higesho/avernum-efp-l10n/releases/tag/ko-v0.1.1) |
| Deutsch (German) | Testversion v0.1.1 (prototype) | [de/](https://higesho.github.io/avernum-efp-l10n/de/) | [de-v0.1.1](https://github.com/higesho/avernum-efp-l10n/releases/tag/de-v0.1.1) |
| Français (French) | version d’essai v0.1.1 (prototype) | [fr/](https://higesho.github.io/avernum-efp-l10n/fr/) | [fr-v0.1.1](https://github.com/higesho/avernum-efp-l10n/releases/tag/fr-v0.1.1) |
| العربية (Arabic) | نسخة تجريبية v0.1.0 (prototype) | [ar/](https://higesho.github.io/avernum-efp-l10n/ar/) | [ar-v0.1.0](https://github.com/higesho/avernum-efp-l10n/releases/tag/ar-v0.1.0) |
| हिंदी (Hindi) | प्रोटोटाइप v0.1.0 (prototype) | [hi/](https://higesho.github.io/avernum-efp-l10n/hi/) | [hi-v0.1.0](https://github.com/higesho/avernum-efp-l10n/releases/tag/hi-v0.1.0) |
| 简体中文 (Simplified Chinese) | 试用版 v0.1.0 (prototype) | [zh-hans/](https://higesho.github.io/avernum-efp-l10n/zh-hans/) | [zh-hans-v0.1.0](https://github.com/higesho/avernum-efp-l10n/releases/tag/zh-hans-v0.1.0) |
| 繁體中文 (Traditional Chinese, Taiwan) | 試玩版 v0.1.0 (prototype) | [zh-hant/](https://higesho.github.io/avernum-efp-l10n/zh-hant/) | [zh-hant-v0.1.0](https://github.com/higesho/avernum-efp-l10n/releases/tag/zh-hant-v0.1.0) |
| 日本語 (Japanese) | v0.9.6 (separate project) | [avernum-efp-jp](https://higesho.github.io/avernum-efp-jp/) | [releases](https://github.com/higesho/avernum-efp-jp/releases/latest) |

More languages will follow, using the same patch engine.

## How it works

`dsound.dll` is a proxy DLL loaded by the game. On the first start it rebuilds the translated
game data from the player's own files using `avernum_l10n/l10n_patch.bin` (a delta, no game data
is redistributed) and saves it in `avernum_l10n/cache`. It then redirects the game's file reads
to the cache, draws the text with a Windows font in the target language (EUC-KR for Korean;
for German and French the game's own letters in MacRoman, with umlaut dots, accents, ß, ç, œ and quotation
marks added by the DLL), and
replaces the strings built into `Avernum.exe` from `avernum_l10n_exe.tsv`.
The game's own files are never modified. Deleting `dsound.dll`, `avernum_l10n.ini` and the
`avernum_l10n` folder restores the original game.

Korean particles (이/가, 을/를, 은/는, 와/과, 으로/로 …) after names the game inserts at run time
are written as `{이/가}` in the translation and chosen by the DLL from the final consonant
of the preceding word.

French line breaking (`wrap=french`) keeps a word together with the following `! ? : ;` and the
text inside « » together with its guillemets.

German text that does not fit a fixed box (the intro slides) is drawn with a smaller game font
(`fit_font=1` in `avernum_l10n.ini`).

## Repository layout

- `avernum_l10n.c`, `build.bat` — the DLL (MSVC x86). `build.bat test` builds a test version with logging.
- `tools/` — extraction, chunking, checking, building the scripts / scenario data / patch / images, and the release ZIP. The language is chosen with the environment variable `L10N_LANG`.
- `trans/` — style sheet (`STYLE_<lang>.md`), glossary, voice notes and the translated chunks (`trans/<lang>/`) of the scripts.
- `trans_scen/`, `trans_exe/` — translations of the scenario data (place names, signs) and of the executable's strings.
- `dist_src/<lang>/` — README and ini that go into the release ZIP.
- `docs/` — GitHub Pages.

Text extracted from the original game is not in this repository; regenerate it with the tools from your own copy.

## License

Code: MIT. Translations: free to reuse for fan translations of this game.
Avernum is a trademark of Spiderweb Software. This project is not affiliated with Spiderweb Software.
