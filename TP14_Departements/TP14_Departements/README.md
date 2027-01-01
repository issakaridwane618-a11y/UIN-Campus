# TP 14 — Département, filières et enseignants

Ce projet réalise l’exercice **14.19, « TP 14 : département, filières et enseignants »**, pages 18 à 21 du chapitre fourni. Il illustre la composition, la propriété partagée avec `std::shared_ptr`, l’observation non possédante avec `std::weak_ptr` et la fabrique utilisant `std::enable_shared_from_this`.

Le scénario crée un département, deux filières et deux enseignants. Les filières désignent chacune un responsable. Lorsqu’un enseignant quitte le département et qu’il ne reste aucun autre propriétaire, son objet est détruit ; sa filière constate alors naturellement que son `weak_ptr` est expiré et affiche « poste vacant », sans notification explicite.

## Fichiers du projet

### `include/departement.hpp`

Le fichier déclare les trois classes.

- `Enseignant` contient son nom. Son destructeur affiche son départ afin de rendre visible sa durée de vie.
- `Filiere` stocke son nom et deux liens faibles : l’un vers le département, l’autre vers l’enseignant responsable. Elle n’est propriétaire ni du département ni de l’enseignant.
- `Departement` hérite de `std::enable_shared_from_this<Departement>`. Il possède les enseignants dans un vecteur de `std::shared_ptr<const Enseignant>` et compose les filières via des `std::unique_ptr<Filiere>`.

Le département est créé par `Departement::creer`, et non par un constructeur public. Cela garantit qu’il est déjà géré par un `shared_ptr` lorsqu’il appelle `weak_from_this()` pour créer une filière.

### `src/departement.cpp`

`Departement::creer` est la fabrique. Le constructeur étant privé, `std::make_shared` ne peut pas y accéder ; l’allocation directe est donc confinée à cette fonction de fabrique, conformément à l’exception illustrée dans le cours.

`recruter` crée un enseignant avec `std::make_shared`, l’ajoute au vecteur du département et retourne un `shared_ptr` à l’appelant. Tant que l’appelant et le département en détiennent un, l’objet a deux propriétaires. `seSeparerDe` retire le propriétaire départemental ; la destruction n’a lieu qu’au départ du dernier propriétaire.

`ouvrirFiliere` crée une filière avec `std::make_unique`. Le vecteur peut déplacer les pointeurs lors d’une réallocation, mais l’objet filière lui-même ne bouge pas : la référence renvoyée reste stable pendant la vie du département.

`Filiere::description` appelle `lock()` sur les deux `weak_ptr`. Si le département ou le responsable n’existe plus, `lock()` renvoie un pointeur vide ; la description utilise alors « sans département » ou « poste vacant ».

### `src/main.cpp`

Ce fichier reproduit la démonstration du chapitre. Les deux `shared_ptr` locaux des enseignants disparaissent à la fin du bloc, mais le département les garde en vie. Après `seSeparerDe("Dr Garba")`, le département supprime son dernier propriétaire de Dr Garba : son destructeur s’exécute et la filière Informatique affiche ensuite « poste vacant ».

### `tests/test_departement.cpp`

Les assertions vérifient la description initiale, le comptage des propriétaires, la durée de vie de l’enseignant, l’expiration automatique du lien faible au départ du département, ainsi que la stabilité de l’adresse d’une filière après l’ajout d’une autre. Elles contrôlent aussi le texte final affiché.

### `Makefile`

Le Makefile utilise GCC et C++20 avec des avertissements (`-Wall`, `-Wextra`, `-Wpedantic`, `-Wconversion`, `-Wshadow`). Il propose des cibles normales et une exécution des tests sous AddressSanitizer/UndefinedBehaviorSanitizer.

## Compiler et lancer

Dans le répertoire du projet :

```bash
make check
make run
```

Pour vérifier les tests avec détection des fuites mémoire :

```bash
make sanitize
```

Pour supprimer les exécutables générés :

```bash
make clean
```

Le corrigé du PDF emploie des éléments de C++23 (`std::println` et `std::format`). Pour compiler dans l’environnement disponible avec GCC 13.3.0, cette solution garde la même logique mais utilise C++20, `std::cout` et des concaténations de chaînes.

## Différence avec le fil rouge UIN-Campus

Les pages 22 à 29 du même chapitre prolongent un projet UIN-Campus déjà existant : UE partagées, modes d’évaluation, résultats des étudiants et nouvelle classe `Semestre`. Les archives de TP précédentes disponibles ici ne contiennent pas ce projet UIN-Campus complet. Cette livraison traite donc le TP autonome 14.19, sans prétendre modifier le fil rouge. Pour intégrer cette seconde partie, il faudra fournir les sources du projet UIN-Campus construit aux chapitres précédents.
