@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul || exit /b 1
cd /d "%~dp0"
rem build.bat      : release dsound.dll (here)
rem build.bat test : test build build\test\dsound.dll ([debug] in the ini works; do not distribute)
rem L10N_LANG (ko, de, fr, zh-hans, zh-hant, ar, hi) picks the version information; the code is the same for every language
if "%L10N_LANG%"=="" set L10N_LANG=ko
set O=build\release
set OUT=dsound.dll
set DEF=
if "%1"=="test" (
  set O=build\test
  set OUT=build\test\dsound.dll
  set DEF=/DAVL10N_TEST
)
if not exist %O% mkdir %O%
rem rc macro names: upper case, "-" -> "_" (zh-hant -> L10N_ZH_HANT)
set RCL=%L10N_LANG:-=_%
for %%U in (KO DE FR ZH_HANS ZH_HANT AR HI) do if /i "%RCL%"=="%%U" set RCL=%%U
rc /nologo /dL10N_%RCL% /fo %O%\avernum_l10n.res avernum_l10n.rc || exit /b 1
cl /nologo /O2 /W3 /D_CRT_SECURE_NO_WARNINGS /utf-8 /LD /MT %DEF% /Fo%O%\ avernum_l10n.c %O%\avernum_l10n.res /link /DEF:dsound.def /OUT:%OUT% /IMPLIB:%O%\dsound.lib || exit /b 1
echo BUILD OK %OUT%
