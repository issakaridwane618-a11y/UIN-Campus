# Explication du code — exercice `Examen`

## 1. Fichier `include/examen.hpp`

La classe `Examen` regroupe les informations et les règles relatives à une épreuve.

### `Creneau`, la classe imbriquée

`Creneau` est déclarée à l’intérieur de `Examen`. Elle contient le jour, l’heure de début exprimée en minutes après minuit et la durée en minutes. La méthode `fin()` calcule l’heure de fin. Le type est imbriqué parce qu’un créneau sert ici à décrire un examen.

### La méthode statique `planifier`

`planifier` est une méthode statique : elle s’appelle sur la classe et ne dépend pas d’un examen déjà créé. Elle vérifie les valeurs avant de construire l’objet. Le constructeur de `Examen` est privé, ce qui oblige les utilisateurs à passer par cette validation.

### Le compteur statique

`nombrePlanifies_` est un attribut `inline static`. Il n’existe qu’une fois pour toute la classe. `nombrePlanifies()` est également statique et permet de lire ce compteur sans posséder d’objet.

Le compteur augmente seulement après les validations et la construction réussie de l’examen. Les demandes refusées ne sont donc pas comptabilisées.

### L’ami caché `seChevauchent`

Cette fonction est déclarée et définie à l’intérieur de la classe avec le mot-clé `friend`. Elle n’est pas une méthode membre ; elle reçoit deux examens. Sa définition peut accéder directement aux salles et aux créneaux privés.

La fonction vérifie d’abord que les examens ont lieu dans la même salle et le même jour. Deux intervalles se chevauchent si le début de chacun précède la fin de l’autre. Ainsi, un examen finissant à 10 h et un autre commençant à 10 h ne sont pas en conflit.

## 2. Fichier `src/examen.cpp`

La fonction locale `heure` convertit une heure en minutes. Elle évite de répéter des multiplications comme `19 * 60` dans les règles.

Le constructeur privé déplace les chaînes dans les membres de l’objet. La méthode `planifier` applique ensuite les contrôles : code et salle non vides, jour de 1 à 6, début entre 7 h et 17 h, durée de 30 minutes à 4 heures, fin au plus tard à 19 h.

Si une règle échoue, une exception `std::invalid_argument` explique le problème. Sinon, l’examen est construit et le compteur augmente.

## 3. Fichier `app/main.cpp`

Le programme conserve les examens valides dans un `std::vector`. La fonction locale `tenter` appelle `planifier` et intercepte les demandes refusées sans interrompre le reste de la démonstration.

Après les saisies, le programme affiche le nombre d’examens valides. Deux boucles parcourent chaque paire d’examens. L’appel non qualifié `seChevauchent(a, b)` trouve l’ami caché par ADL, puis affiche les conflits détectés.

## 4. Fichier `tests/test_examen.cpp`

Les tests vérifient les conflits dans une même salle et le même jour, les créneaux adjacents, les salles différentes, les jours différents et les valeurs limites. Ils vérifient aussi que les demandes invalides lèvent une exception et ne modifient pas le compteur.

## 5. Compilation

`make run` compile en mode optimisé et lance la démonstration. `make test` compile et exécute les tests sous AddressSanitizer et UndefinedBehaviorSanitizer.

Le fil rouge des pages 24 à 30 du PDF étend les classes UIN-Campus `Etudiant` et `Promotion`. Cette archive traite l’exercice autonome `Examen` des pages 21 à 23 ; l’intégration du fil rouge demanderait le code du projet UIN-Campus précédent.
