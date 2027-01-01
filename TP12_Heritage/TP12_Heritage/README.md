# TP 12 — L’étudiant moniteur

Ce projet autonome traite le TP de la page 22 du chapitre 12. Il montre le problème du losange en héritage multiple, sa correction par héritage virtuel, puis la modélisation d’un contrat de monitorat par composition et `std::optional`.

## Compiler et lancer

Prérequis : GCC compatible C++20 et `make`.

```bash
make run
make test
```

`make run` affiche l’ordre de construction, compare les tailles des deux variantes de `Moniteur` et démontre l’ajout puis la suppression d’un contrat. `make test` exécute les tests sous AddressSanitizer et UndefinedBehaviorSanitizer.

## Fichiers

- `include/monitorat.hpp` : déclarations des trois modèles.
- `src/monitorat.cpp` : constructeurs et opérations du contrat.
- `app/main.cpp` : démonstration des parties A et B.
- `tests/test_monitorat.cpp` : tests du nom partagé par héritage virtuel et du contrat optionnel.
- `EXPLICATION.md` : explication en français.

Les tailles affichées par `sizeof` varient selon le compilateur et la plateforme. Le fil rouge UIN-Campus des pages 24 à 32 nécessite le code du projet précédent et n’est pas intégré dans cette version autonome.
