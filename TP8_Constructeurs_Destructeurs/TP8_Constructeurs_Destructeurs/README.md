# TP 8 — Constructeurs et destructeurs (C++)

Projet réalisé à partir du TP 8 « observer le cycle de vie » du support de POO en C++.

## Contenu

- `main.cpp` : expériences des parties A, B et C.
- Partie A1 : construction/destruction d'objets membres avec `Salle`.
- Partie A2 : explication du lien entre temporaire et référence (voir commentaires).
- Partie A3 : exemple de fuite mémoire volontaire (commenté pour éviter une fuite).
- Partie A4 : destruction automatique avec `std::unique_ptr`.
- Partie B : exception pendant la construction et destruction des membres déjà construits.
- Partie C : comparaison de `push_back`, `emplace_back` et `reserve`.

## Compiler avec VS Code (Windows + MinGW-w64)

1. Installer un compilateur GCC C++ (MinGW-w64) et VS Code.
2. Vérifier que `g++` est accessible dans le terminal :
   ```powershell
   g++ --version
   ```
3. Ouvrir le dossier `TP8_Constructeurs_Destructeurs` dans VS Code.
4. Ouvrir le terminal intégré : **Terminal > New Terminal**.
5. Compiler :
   ```powershell
   g++ -std=c++20 -Wall -Wextra -Wpedantic -g main.cpp -o tp8.exe
   ```
6. Exécuter :
   ```powershell
   .\tp8.exe
   ```

## Compiler sous Linux

```bash
g++ -std=c++20 -Wall -Wextra -Wpedantic -g main.cpp -o tp8
./tp8
```

## Points à observer

- Les membres d'un objet sont construits dans l'ordre de leur déclaration.
- Ils sont détruits dans l'ordre inverse.
- Si le constructeur de `Fragile` lève une exception, le destructeur de `Fragile` ne s'exécute pas, mais ses membres déjà construits sont détruits.
- `std::unique_ptr` libère automatiquement l'objet à la sortie du bloc.
- `reserve(3)` évite les réallocations du vecteur pour trois éléments.
- `emplace_back` construit directement l'élément dans le vecteur.

Le nombre exact de copies lors des réallocations peut dépendre de l'implémentation de la bibliothèque standard. Le support de cours donne les valeurs attendues pour les variantes étudiées : 6, 3, 3 et 0.
