Avernum: Escape From the Pit – traduction française (version d’essai) __VERSION__
==============================================================================

Un patch non officiel pour jouer en français au jeu de rôle « Avernum: Escape From the Pit » de Spiderweb
Software (version Steam). Dialogues, livres, quêtes, noms d’objets, textes de l’interface, panneaux et
cartes : presque tous les textes du jeu s’affichent en français.

Page d’information : __PAGE_URL__

Ceci est une version d’essai. La traduction a été réalisée avec l’aide d’une IA et n’a pas encore été
entièrement relue en jeu. Si vous remarquez des phrases maladroites, des erreurs de traduction ou des
problèmes d’affichage, signalez-les sur GitHub Issues.


■ Version prise en charge
  Testé avec la version Steam d’Avernum: Escape From the Pit (App ID 208400).
  Les autres versions (GOG, Humble, etc.) devraient aussi fonctionner, mais n’ont pas été testées.
  Avec une version non prise en charge, la traduction se désactive d’elle-même et le jeu démarre
  normalement en anglais.


■ Installation
  Copiez les fichiers du ZIP (dsound.dll, avernum_l10n.ini et le dossier avernum_l10n) dans le dossier
  du jeu (celui qui contient Avernum.exe).
  Pour ouvrir le dossier du jeu dans Steam : clic droit sur le jeu → « Gérer » → « Parcourir les fichiers locaux ».

  Lancez ensuite le jeu depuis Steam comme d’habitude.
  Au premier lancement, les données françaises sont créées à partir de vos propres fichiers du jeu et
  enregistrées dans le dossier avernum_l10n\cache. Les fichiers d’origine du jeu ne sont pas modifiés.

  Le patch ne contient aucun fichier d’origine du jeu (seulement les différences avec la version française).


■ Désinstallation
  Supprimez dsound.dll, avernum_l10n.ini et le dossier avernum_l10n du dossier du jeu.


■ Réglages
  Dans avernum_l10n.ini, vous pouvez changer la police des lettres absentes de la police du jeu
  (ç, î, ï, œ, « ») et des accents (par défaut : Palatino Linotype gras), ainsi que leur opacité,
  leur taille et leur position. É, è, à, ô, etc. sont composés des lettres du jeu et des accents de cette police.


■ Polices
  Les textes français dans les images du jeu (menus, cartes) utilisent la police IM FELL English
  d’Igino Marini (SIL Open Font License 1.1, voir avernum_l10n\OFL.txt).


■ En cas de problème
  ・Des textes restent en anglais : ouvrez avernum_l10n\avernum_l10n.log et regardez si « not translated »
    y figure. Si un fichier du jeu diffère de l’original (mise à jour ou autres mods), ce fichier reste
    en anglais. « Vérifier l’intégrité des fichiers du jeu » dans Steam peut aider.
  ・Le jeu démarre entièrement en anglais : regardez si « not supported » figure dans
    avernum_l10n\avernum_l10n.log. Dans ce cas, votre Avernum.exe n’est pas prise en charge.


■ Remarques
  ・Si vous chargez une sauvegarde de la version anglaise, les textes déjà enregistrés (notes, entrées du
    journal, noms des personnages, etc.) peuvent rester en anglais. Il est conseillé de commencer une
    nouvelle partie.
  ・La fenêtre de choix de la résolution avant le lancement du jeu (une fenêtre Windows) reste en anglais.
  ・Les mots de passe à taper au clavier pendant les dialogues (par exemple « Kro Bas Eng Kai ») sont
    comparés en anglais par le jeu ; ils s’affichent et se tapent donc comme dans l’original.


■ Historique des versions
  __VERSION__ (2026-12-16)
    Un titre coupé dans la table des matières de l’aide a été raccourci (« Déplacements, attaques »).
  v0.1.0 (2026-12-12)
    Première version d’essai.


■ Avertissement
  Ceci est une traduction non officielle réalisée par des fans, sans lien avec Spiderweb Software.
  Vous l’utilisez à vos propres risques. Aucune responsabilité n’est assumée pour les dommages liés
  à l’utilisation de ce patch.
  Avernum est une marque de Spiderweb Software.
