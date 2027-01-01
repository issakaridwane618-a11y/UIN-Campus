# TP 10 — Membres statiques, amitié et classes imbriquées

Cette solution autonome implémente l’exercice `Examen` des pages 21 à 23 du PDF : classe imbriquée `Creneau`, fabrique statique, compteur de planifications réussies et fonction amie cachée de détection des conflits.

## Compiler et tester

Prérequis : GCC compatible C++20 et `make`.

```bash
make run
make test
```

`make run` lance la démonstration. `make test` compile les tests avec AddressSanitizer et UndefinedBehaviorSanitizer.

## Fichiers

- `include/examen.hpp` : interface, classe imbriquée et fonction amie.
- `src/examen.cpp` : validations et compteur.
- `app/main.cpp` : démonstration des planifications et conflits.
- `tests/test_examen.cpp` : tests des limites et cas de refus.
- `EXPLICATION.md` : explication des parties du code en français.

Le fil rouge des pages 24 à 30 adapte les classes `Matricule`, `Etudiant` et `Promotion` de UIN-Campus. Comme le projet précédent n’était pas joint, cette archive ne prétend pas modifier ni remplacer ces classes ; elle se limite à l’exercice autonome `Examen`.
