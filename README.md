# TP 9 — Copie et déplacement : tableau dynamique

Ce dossier contient une solution autonome des parties A à C du TP. Elle réalise la gestion manuelle d’un tableau de notes, vérifie copie et déplacement, puis compare quatre variantes lors des réallocations d’un `std::vector`.

## Compilation et exécution

Prérequis : GCC compatible C++20 et `make`.

```bash
make test
make test-copy-swap
make benchmark
```

- `make test` compile avec AddressSanitizer et UndefinedBehaviorSanitizer, puis exécute les tests.
- `make test-copy-swap` recompile avec l’affectation par copie-échange de la partie B.
- `make benchmark` compile en optimisation `-O2` et lance les mesures de la partie C.

Les exécutables sont placés dans `build/`.

## Fichiers

- `include/tableau_notes.hpp` : classe générique de gestion manuelle de tableau, alias des variantes de benchmark, et version fondée sur `std::vector`.
- `src/main.cpp` : assertions de propriétés, tests fonctionnels et mesure des performances.
- `Makefile` : commandes reproductibles de compilation, test et benchmark.

## Résultats observés dans l’environnement de compilation

Les tests fonctionnels sont passés sous ASan et UBSan. La compilation a réussi sans avertissement après correction du test d’auto-déplacement.

Une exécution du benchmark avec GCC 13.3.0, `-O2`, a donné :

| Variante | Temps mesuré | Copies | Déplacements |
|---|---:|---:|---:|
| Déplacement `noexcept` | 22,65 ms | 0 | 2 023 |
| Déplacement sans `noexcept` | 29,58 ms | 1 023 | 1 000 |
| Copie seulement | 32,16 ms | 2 023 | 0 |
| `std::vector<double>` — règle du zéro | 21,67 ms | — | — |

Ces temps proviennent d’une seule exécution sur la machine de compilation. Ils servent à illustrer les différences et ne prédisent pas les résultats sur un autre ordinateur. Le nombre d’opérations montre que `std::vector` déplace les éléments existants lors de ses réallocations si le déplacement est `noexcept`. Sans cette garantie, il copie afin de préserver l’état du conteneur en cas d’exception.

## Partie D

La partie D demande de modifier la classe `Tracer` du TP 8, qui n’est pas incluse dans le PDF reçu. Pour produire une correction exactement compatible avec ce TP, ajoutez le fichier source de `Tracer` ou le dossier du TP 8. La partie A à C est déjà indépendante de ce fichier.
