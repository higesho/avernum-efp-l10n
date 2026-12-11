"""Assemble the release ZIP (drop-in layout: copy the contents into the game folder).

usage:
    python -I build_release.py ORIGINAL_ROOT GAME_ROOT OUT_DIR VERSION PAGE_URL

ORIGINAL_ROOT: a game-folder-shaped copy of the untouched files ("Avernum Files/...").
GAME_ROOT:     a game-folder-shaped tree with the translated files built in.
The language is L10N_LANG (default ko). The DLL, the exe-string table and
dist_src/<lang>/ (avernum_l10n.ini, README_<LANG>.txt) are taken from this repository.
Writes OUT_DIR/AvernumEFP_<LANG>_<VERSION>.zip with
    dsound.dll, avernum_l10n.ini, avernum_l10n/l10n_patch.bin, avernum_l10n/avernum_l10n_exe.tsv,
    avernum_l10n/README_<LANG>.txt
"""
import os
import shutil
import subprocess
import sys
import zipfile

sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import l10n  # noqa: E402

HERE = os.path.dirname(os.path.abspath(__file__))
MOD = os.path.dirname(HERE)
SRC = os.path.join(MOD, 'dist_src', l10n.L)
README = 'README_' + l10n.L.upper() + '.txt'


def main(argv):
    if len(argv) != 5:
        print(__doc__)
        return 2
    orig, game, out, version, page = argv
    name = 'AvernumEFP_' + l10n.L.upper() + '_' + version
    stage = os.path.join(out, name)
    shutil.rmtree(stage, ignore_errors=True)
    data = os.path.join(stage, 'avernum_l10n')
    os.makedirs(data)
    subprocess.check_call([sys.executable, '-I', os.path.join(HERE, 'make_patch.py'), orig, game,
                           os.path.join(data, 'l10n_patch.bin')])
    shutil.copy2(os.path.join(MOD, 'dsound.dll'), os.path.join(stage, 'dsound.dll'))
    shutil.copy2(os.path.join(SRC, 'avernum_l10n.ini'), os.path.join(stage, 'avernum_l10n.ini'))
    shutil.copy2(os.path.join(MOD, l10n.EXE_TSV), os.path.join(data, 'avernum_l10n_exe.tsv'))
    if os.path.exists(os.path.join(SRC, 'OFL.txt')):   # font license for text drawn into images
        shutil.copy2(os.path.join(SRC, 'OFL.txt'), os.path.join(data, 'OFL.txt'))
    t = open(os.path.join(SRC, README), encoding='utf-8').read()
    t = t.replace('__VERSION__', version).replace('__PAGE_URL__', page).replace('\r\n', '\n').replace('\n', '\r\n')
    with open(os.path.join(data, README), 'w', encoding='utf-8-sig', newline='') as fh:
        fh.write(t)

    zpath = os.path.join(out, name + '.zip')
    with zipfile.ZipFile(zpath, 'w', zipfile.ZIP_DEFLATED, compresslevel=9) as z:
        for dirpath, _, files in os.walk(stage):
            for fn in sorted(files):
                p = os.path.join(dirpath, fn)
                z.write(p, os.path.relpath(p, stage).replace('\\', '/'))   # contents at the ZIP root
    print('wrote', zpath, os.path.getsize(zpath), 'bytes')
    return 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
