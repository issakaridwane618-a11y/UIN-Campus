# Explication du code — TP 11 Matrice

## 1. `include/matrice.hpp` : interface de la classe

### Dimensions et stockage

La classe conserve le nombre de lignes et de colonnes. Les éléments sont stockés dans un seul `std::vector<double>`, dans l’ordre ligne par ligne. La case `(i, j)` correspond à la position `i * colonnes + j` dans ce vecteur.

Cette représentation évite une allocation distincte par ligne. Elle permet aussi à `std::vector` de gérer automatiquement la mémoire. La classe suit ainsi la règle du zéro pour la copie, le déplacement et la destruction.

### Constructeurs et accès

Le constructeur à trois paramètres crée une matrice de dimensions données et remplit toutes ses cases avec la valeur fournie, qui vaut zéro par défaut. L’autre constructeur accepte une liste de lignes. Il vérifie que chaque ligne a la même longueur et refuse une liste irrégulière.

`operator()(i, j)` donne l’accès mutable ou constant à une case. Une assertion vérifie que les indices sont dans les limites. Si le compilateur prend en charge la syntaxe C++23, `operator[](i, j)` délègue à `operator()(i, j)`. En C++20, on utilise les parenthèses.

### Opérateurs arithmétiques

`operator+=` et `operator-=` modifient la matrice courante. Ils vérifient d’abord que les deux matrices ont les mêmes dimensions. Les opérateurs binaires `+` et `-` prennent ensuite une copie gauche, appliquent l’opération composée et renvoient le résultat.

`operator*=` applique un facteur à toutes les valeurs. Les deux opérateurs libres permettent d’écrire aussi bien `matrice * facteur` que `facteur * matrice`.

Le produit de deux matrices utilise une surcharge différente. Il exige que le nombre de colonnes de la matrice gauche soit égal au nombre de lignes de la matrice droite. La case résultat `(i, j)` est la somme des produits `gauche(i, k) * droite(k, j)`.

### Égalité, transposition et flux

L’égalité par défaut compare successivement les dimensions puis le vecteur de valeurs. Deux matrices de formes différentes ne sont donc pas égales.

`transposee()` crée une matrice de dimensions inversées et place l’élément `(i, j)` à la position `(j, i)`.

`operator<<` écrit les valeurs ligne par ligne avec deux chiffres après la virgule. Il sauvegarde puis restaure les réglages de format du flux afin de ne pas modifier le comportement des affichages suivants.

## 2. `src/matrice.cpp` : logique métier

`nombreElements` contrôle que le produit des dimensions ne déborde pas le type `std::size_t`. Les constructeurs utilisent cette fonction avant d’allouer les éléments.

`verifierMemesDimensions` centralise la règle nécessaire aux additions et soustractions. En cas d’incompatibilité, une `std::invalid_argument` contient les deux formes comparées.

Le produit matriciel applique trois boucles imbriquées : une pour chaque ligne de gauche, une pour chaque colonne de droite et une pour additionner les produits intermédiaires. Une forme impossible déclenche une exception avant tout calcul.

## 3. `app/main.cpp` : moyennes pondérées

La matrice `notes` a quatre lignes et trois colonnes. Chaque ligne représente un étudiant et chaque colonne une UE. Le vecteur colonne `coefficients` contient les poids 4, 3 et 2.

Le produit `notes * coefficients` calcule une somme pondérée pour chaque étudiant. La division par la somme des coefficients, 9, donne les moyennes. Le calcul est exprimé par `(notes * coefficients) * (1.0 / 9.0)`.

## 4. `tests/test_matrice.cpp` : vérifications

Les tests contrôlent les dimensions et l’accès à une valeur, les opérations `+`, `-` et `*`, les deux ordres de multiplication par un scalaire, l’égalité, `+=`, `-=`, `*=`, la transposition et l’affichage.

Ils vérifient aussi le refus d’une liste de lignes irrégulières, des dimensions incompatibles, d’un produit impossible et de dimensions dont le produit déborderait `std::size_t`. Enfin, ils comparent les quatre moyennes pondérées aux résultats numériques attendus.

## 5. Compilation

`make run` construit l’application de démonstration en C++20 et l’exécute. `make test` compile les tests avec AddressSanitizer et UndefinedBehaviorSanitizer. Les erreurs de compilation éventuelles s’affichent dans le terminal avec leur fichier et leur ligne.
