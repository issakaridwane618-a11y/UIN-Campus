# TP 11 — Classe Matrice et surcharge des opérateurs

Le projet implémente une classe de matrices de réels stockée dans un `std::vector<double>` aplati. Il couvre les constructeurs, l’accès par indices, l’addition et la soustraction, la multiplication scalaire et matricielle, l’égalité, la transposition et l’affichage. La démonstration calcule les moyennes pondérées de quatre étudiants dans trois UE.

## Compilation et exécution

Prérequis : GCC compatible C++20 et `make`.

```bash
make run
make test
```

`make run` compile en mode optimisé et affiche les notes ainsi que leurs moyennes. `make test` compile sous AddressSanitizer et UndefinedBehaviorSanitizer, puis exécute les tests de fonctionnement et de validation des dimensions.

L’opérateur à deux indices `m[i, j]` est ajouté seulement si la fonctionnalité C++23 est détectée par le compilateur. L’accès portable en C++20 reste `m(i, j)`.

La compilation et les tests ont aussi été vérifiés en C++23 avec GCC 13.3.0 ; le test conditionnel de `m[i, j]` s’exécute dans ce mode.

## Fichiers

- `include/matrice.hpp` : interface et opérateurs déclarés dans la classe.
- `src/matrice.cpp` : validations, calculs et affichage.
- `app/main.cpp` : exemple des moyennes pondérées.
- `tests/test_matrice.cpp` : tests des opérations, limites et erreurs.
- `EXPLICATION.md` : explication détaillée du rôle de chaque partie.
