# Bunker Run

Mini-projet C++ oriente objet realise directement avec l'API Windows (`Win32 + GDI`).

Le joueur doit courir jusqu'au bunker avant la fin du chrono, eviter les obstacles generes aleatoirement et survivre aux collisions. Le premier choc blesse le joueur et retire du temps. Un second choc ou un obstacle mortel met fin a la partie.

## Fonctionnalites

- Menu principal avec `Jouer`, `A propos` et `Quitter`
- Ecran `A propos` avec explication de la methodologie
- Jeu 2D mono-joueur avec chrono, progression et objectif de bunker
- Joueur capable de courir, sauter et se baisser
- Obstacles au sol et en l'air generes aleatoirement
- Etats du joueur : sain, blesse, mort
- Mode plein ecran avec `F11`
- Effets sonores Win32 sans fichiers externes
- Ressource Windows avec icone et metadonnees d'executable

## Commandes

- `Entree` : valider dans le menu
- `Haut` / `Bas` : naviguer dans le menu
- `Droite` : accelerer et avancer
- `Gauche` : ralentir
- `Espace` ou `Haut` : sauter
- `Bas` : se baisser
- `F11` : basculer fenetre / plein ecran
- `Echap` : revenir au menu principal

## Prerequis

- Visual Studio recent avec le developpement C++
- Ou Visual Studio 2019 avec le toolset `v142`
- Aucun paquet externe a installer

## Ouvrir avec Visual Studio

Fichiers prets a ouvrir :

- `BunkerRun.sln`
- `BunkerRun.VS2019.sln`

Utilisation recommandee :

1. Ouvrir `BunkerRun.sln` dans Visual Studio recent.
2. Selectionner `Debug|x64` ou `Release|x64`.
3. Definir `BunkerRun` comme projet de demarrage.
4. Compiler puis lancer.

Alternative Visual Studio 2019 :

1. Ouvrir `BunkerRun.VS2019.sln`.
2. Verifier que le toolset `v142` est installe.
3. Compiler puis lancer.

## Compilation avec CMake

```powershell
cmake -S . -B build
cmake --build build --config Debug
```

## Ressources Windows

Le projet Windows inclut :

- `resources/BunkerRun.ico` : icone de l'application
- `resources/BunkerRun.rc` : script de ressources
- `resources/resource.h` : identifiants de ressources

## Structure

- `include/` : classes et utilitaires
- `src/` : implementation complete du jeu
- `resources/` : icone et ressource Windows
- `assets/` : documentation locale du projet
