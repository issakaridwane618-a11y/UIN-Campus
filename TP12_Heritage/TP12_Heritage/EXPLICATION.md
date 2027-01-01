# Explication du code — TP 12 : l’étudiant moniteur

## 1. `include/monitorat.hpp`

Le fichier contient trois modélisations isolées dans des espaces de noms différents. Cela permet de comparer les variantes dans un seul programme sans mélanger leurs classes.

### 1.1 Losange sans héritage virtuel

`Etudiant` et `Employe` dérivent chacun de `Personne`. `Moniteur` dérive des deux. L’objet contient donc deux sous-objets `Personne`, un apporté par chaque branche.

Le nom de l’étudiant existe deux fois. L’expression `premier.nom()` est donc ambiguë et ne compile pas. Il faudrait préciser la branche, par exemple `Etudiant::nom()`, mais cela ne résout pas la duplication des données.

### 1.2 Héritage virtuel

Dans la seconde variante, `Etudiant` et `Employe` héritent de `public virtual Personne`. Le losange ne contient alors qu’un seul sous-objet `Personne` partagé.

La classe la plus dérivée, `Moniteur`, initialise explicitement cette base virtuelle avec `Personne{nom}`. Les appels de `Personne` écrits dans les constructeurs de `Etudiant` et `Employe` sont ignorés lorsque ces classes sont construites comme bases de `Moniteur`. Le nom devient accessible sans ambiguïté.

Le programme affiche `sizeof` pour comparer les deux objets. La taille exacte n’est pas fixe : elle dépend du compilateur et de l’ABI. L’héritage virtuel ajoute généralement des informations internes pour retrouver la base partagée.

### 1.3 Composition du contrat

La partie B représente « un étudiant peut avoir un contrat ». `ContratMonitorat` contient l’indemnité et l’UE encadrée. `Etudiant` possède un `std::optional<ContratMonitorat>`.

`signerContrat` place une valeur dans l’optional. `estMoniteur` vérifie si cette valeur existe. `terminerContrat` la retire avec `reset()`. L’étudiant reste le même objet pendant tout le cycle de vie du contrat.

## 2. `src/monitorat.cpp`

Les constructeurs affichent leur nom pour rendre visible l’ordre de construction. Sans héritage virtuel, `Personne` apparaît deux fois. Avec héritage virtuel, la base commune est construite une fois avant `Etudiant` et `Employe`.

Les constructeurs déplacent les chaînes reçues par valeur vers leurs attributs avec `std::move`. Le contrat est lui aussi déplacé dans `std::optional` lorsqu’il est signé.

## 3. `app/main.cpp`

Le programme crée d’abord un `Moniteur` avec le losange classique. L’appel ambigu `premier.nom()` est écrit en commentaire car il empêcherait la compilation. Il affiche ensuite la variante virtuelle et le nom récupéré sans ambiguïté.

La dernière partie crée un étudiant ordinaire, lui fait signer un contrat de monitorat, affiche l’indemnité et l’UE, puis termine le contrat. La dernière vérification montre que l’étudiant n’est plus moniteur, tout en restant le même objet.

## 4. `tests/test_monitorat.cpp`

Les tests vérifient que le `Moniteur` virtuel expose un nom unique, et qu’un étudiant passe de l’état sans contrat à l’état avec contrat, puis revient à l’état sans contrat après `terminerContrat()`.

## 5. Limite du périmètre autonome

Les pages 24 à 32 poursuivent le projet UIN-Campus en faisant dériver `Etudiant`, `Enseignant` et `Administratif` d’une nouvelle classe `Personne`. Cette évolution modifie des classes déjà présentes dans le projet de cours. Comme le code UIN-Campus précédent n’a pas été fourni, l’archive traite le TP autonome de l’étudiant moniteur, pas cette intégration.
