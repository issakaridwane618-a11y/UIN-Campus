# TP 15 — Un import « tout ou rien »

## Contenu
- `main.cpp` : solution complète du TP 15, avec analyse par `std::expected`,
  exception personnalisée `ImportInvalide` et import atomique de `Carnet`.
- `CMakeLists.txt` : configuration de compilation en C++23.

## Compilation
Le TP utilise `std::expected` et `std::format` : il faut un compilateur C++23
récent et une bibliothèque standard qui les implémente (par exemple GCC 13+
selon la version de libstdc++, ou Clang avec libc++ récent).

Avec GCC :
```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -O2 main.cpp -o tp15
./tp15
```

Ou avec CMake :
```bash
cmake -S . -B build
cmake --build build
./build/tp15
```

## Résultat attendu
```text
import refusé : 3 ligne(s) invalide(s)
  - ligne 2 : note illisible : « abc »
  - ligne 3 : note hors barème : 25
  - ligne 4 : format attendu : matricule;codeUE;note
Le carnet contient toujours 0 note(s)
Import réussi : 3 note(s) dans le carnet
```

## Réponses aux questions du TP

1. **Pourquoi `std::expected` pour chaque ligne ?**  
   Une ligne invalide est une erreur attendue et locale. `std::expected` permet
   de collecter les erreurs de toutes les lignes sans interrompre l'analyse au
   premier problème.

2. **Pourquoi une exception pour l'import global ?**  
   L'échec global de l'opération est traité plus haut dans le programme.
   L'exception propage l'échec et transporte l'ensemble des lignes fautives.

3. **Quelles étapes peuvent échouer et pourquoi la garantie est-elle forte ?**  
   L'analyse, les allocations des vecteurs, la collecte des erreurs, la copie de
   l'ancien carnet et la construction du nouvel état peuvent échouer. Elles se
   déroulent toutes avant la modification de `saisies_`. La dernière opération,
   `swap`, échange les états sans exception avec l'allocateur standard. Le carnet
   reste donc inchangé si une étape précédente échoue.

4. **Pourquoi `std::shared_ptr` pour les erreurs ?**  
   Une exception doit être copiable sans que sa copie puisse échouer. Copier un
   `std::vector<std::string>` peut demander une allocation et lever
   `std::bad_alloc`, alors que copier un `std::shared_ptr` ne réalise pas cette
   allocation. Le contenu est en plus exposé en lecture seule.

## Améliorations de robustesse incluses
- Vérification qu'il y a exactement trois champs séparés par deux `;`.
- Rejet des champs obligatoires vides, y compris ceux qui ne contiennent que
  des espaces.
- Acceptation du point ou de la virgule comme séparateur décimal.
- Rejet des valeurs non finies (`NaN`, `inf`) et des notes hors de `[0, 20]`.
- Interception de l'exception métier avant l'exception standard.
