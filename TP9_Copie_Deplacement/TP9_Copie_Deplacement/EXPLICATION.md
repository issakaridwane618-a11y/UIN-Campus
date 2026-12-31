# Explication du code — TP 9

## 1. `include/tableau_notes.hpp`

### 1.1 Classe `BasicTableauNotes`

La classe possède deux attributs : `taille_`, le nombre de notes, et `notes_`, un pointeur vers un tableau dynamique de `double`. Le but est de gérer manuellement la mémoire pour mettre en pratique la règle des cinq.

Le constructeur reçoit la taille et alloue le tableau. Pour une taille nulle, il garde un pointeur nul. Le destructeur libère le tableau avec `delete[]`. C’est pourquoi chaque copie et chaque déplacement doit maintenir correctement l’association entre pointeur et mémoire.

### 1.2 Copie profonde

Le constructeur de copie alloue un nouveau tableau de même taille, puis copie chaque note. L’objet copié possède donc son propre bloc mémoire. Modifier la copie ne modifie pas l’original.

Dans la version de la partie A, l’affectation par copie alloue et remplit d’abord un nouveau tableau. Elle ne détruit l’ancien tableau qu’après la réussite de l’allocation. Si l’allocation échoue, l’objet de gauche conserve son ancien contenu. Le test `this != &autre` protège aussi l’auto-affectation.

### 1.3 Déplacement

Le constructeur de déplacement récupère le pointeur de la source avec `std::exchange`. Il met ensuite la source à zéro et à `nullptr`. Le destructeur de l’objet source ne libère ainsi pas deux fois le même tableau.

L’affectation par déplacement libère d’abord la ressource détenue par la destination, puis lui transfère celle de la source. La vérification `this != &autre` rend l’auto-déplacement sûr dans cette implémentation.

Le déplacement `noexcept` promet qu’il ne lance pas d’exception. `std::vector` peut alors déplacer ses éléments existants lors d’une réallocation. Si le déplacement pourrait échouer et que la copie existe, le conteneur peut choisir la copie pour conserver une garantie de sûreté.

### 1.4 Accès aux notes et variantes

`taille()` renvoie le nombre de notes. `operator[]` fournit l’accès en lecture ou en écriture et vérifie l’indice. Un indice invalide provoque `std::out_of_range`.

Les alias nommés isolent les variantes demandées :

- `TableauNotes` possède un déplacement déclaré `noexcept` ;
- `TableauNotesDeplacementLent` possède un déplacement qui n’est pas `noexcept` ;
- `TableauNotesCopieSeulement` ne déclare pas de constructeur de déplacement utilisable ;
- `TableauNotesRegleZero` laisse `std::vector<double>` gérer la mémoire sans écrire de fonctions spéciales.

Les compteurs de copies et de déplacements servent seulement à observer ce que fait `std::vector` durant le benchmark.

### 1.5 Copie-échange — partie B

Avec la macro `TABLEAU_NOTES_COPY_SWAP`, les deux opérateurs d’affectation sont remplacés par un seul opérateur qui reçoit son argument par valeur. L’argument est copié si l’appel reçoit une lvalue, ou déplacé s’il reçoit une rvalue. La fonction échange ensuite son contenu avec l’objet courant.

L’échange ne lance pas d’exception et l’objet temporaire détruit ensuite l’ancien contenu. Cette forme réduit le nombre d’opérateurs à maintenir. En contrepartie, la copie éventuelle est moins visible dans le corps de l’opérateur.

## 2. `src/main.cpp`

### 2.1 Assertions de compilation

Les `static_assert` demandent au compilateur de vérifier les propriétés des types avant l’exécution. Ils confirment que la classe principale est copiable et déplaçable sans exception. Ils vérifient aussi que les variantes sans déplacement `noexcept` ne satisfont pas cette dernière propriété.

### 2.2 Tests fonctionnels

`testerTableauNotes()` crée un tableau, écrit des valeurs, puis vérifie :

- la copie profonde, en modifiant la copie sans changer l’original ;
- l’affectation par copie et l’auto-affectation ;
- le constructeur et l’affectation par déplacement ;
- l’état vide de l’objet source après déplacement ;
- l’auto-déplacement ;
- les insertions dans un `std::vector`, qui provoquent plusieurs réallocations.

Si une assertion échoue, le programme s’arrête. Si toutes passent, il affiche le message de réussite.

### 2.3 Fonction de mesure

`mesurer<TypeTableau>()` crée mille tableaux de dix mille notes chacun, sans réserver la capacité du vecteur. Elle chronomètre la construction et les insertions avec `std::chrono::steady_clock`.

La fonction affiche le temps et, pour les classes qui possèdent des compteurs, le nombre de copies et de déplacements. Les mesures dépendent du matériel, du compilateur, des options d’optimisation et de la charge de la machine. Il faut donc présenter les résultats comme des observations, pas comme des constantes garanties.

### 2.4 Fonction `main`

Sans argument, le programme exécute les tests fonctionnels. Avec `--bench`, il lance les quatre variantes du benchmark. Cette séparation évite de lancer les mesures longues à chaque test.

## 3. `Makefile`

Le Makefile regroupe les commandes. `make test` utilise les sanitizers pour détecter les erreurs de mémoire et certains comportements indéfinis. `make test-copy-swap` vérifie aussi la variante de la partie B. `make benchmark` active `-O2` pour comparer les performances dans un mode optimisé.

## 4. Partie D à compléter

Le PDF demande de modifier `Tracer` du TP 8, qui n’est pas fourni avec le document. Le code de `Tracer` est nécessaire pour conserver exactement ses attributs, ses signatures et les quatre variantes expérimentales demandées. Dès réception de ce fichier, la partie D pourra être adaptée et compilée avec le reste.
