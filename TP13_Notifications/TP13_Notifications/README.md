# TP 13 — Notifications de résultats (C++20)

Ce projet autonome traite l’exercice **13.21, « Travaux pratiques — TP 13 : les notifications de résultats »** du chapitre 13, pages 22 à 26 du PDF fourni. Il met en pratique le polymorphisme dynamique, l’idiome NVI, la possession polymorphe avec `std::unique_ptr` et une capacité facultative découverte par `dynamic_cast`.

## Ce que fait le programme

Le programme simule l’envoi des résultats universitaires par SMS ou par courriel. Chaque envoi passe d’abord par `Notificateur::envoyer`, méthode publique non virtuelle. Elle refuse les messages vides, demande au canal si le destinataire est valide, effectue la transmission puis incrémente le compteur uniquement après une transmission réussie.

- Le SMS accepte un numéro nigérien au format `+227` suivi de huit chiffres et limite l’affichage à 160 caractères Unicode (points de code UTF-8).
- Le courriel suit les conditions simples du sujet : un `@` non initial, puis un point situé après cet `@`.
- L’accusé de réception est une capacité propre au courriel. Dans cette simulation, le dernier destinataire courriel est considéré comme ayant reçu le message.
- Les transmissions sont simulées par des affichages dans le terminal : aucun SMS ni courriel réel n’est envoyé.

## Structure et explication de chaque partie

### `include/notificateur.hpp` — contrats des classes

`Notificateur` est la classe de base polymorphe. Son destructeur virtuel permet de détruire correctement un objet dérivé à travers un pointeur de base. `envoyer` est la méthode publique non virtuelle : c’est la partie **NVI** (« Non-Virtual Interface »), qui protège l’ordre obligatoire validation → transmission → comptage. `canal` est virtuelle pure pour que chaque canal fournisse son nom.

Les méthodes virtuelles pures privées `destinataireValide` et `transmettre` sont les « points d’extension » des classes dérivées. Elles restent privées pour empêcher l’appel direct depuis le code utilisateur : celui-ci doit passer par la méthode contrôlée `envoyer`.

`AvecAccuseReception` représente une capacité optionnelle séparée. `NotificateurSMS` ne l’implémente pas ; `NotificateurCourriel` l’implémente. Les classes de canal sont `final` dans cet exercice : elles ne sont pas destinées à être dérivées davantage.

### `src/notificateur.cpp` — règles métier et transmission simulée

`Notificateur::envoyer` rejette d’abord un message vide, ensuite un destinataire invalide. Les erreurs sont signalées par `std::invalid_argument`. Le compteur n’est incrémenté qu’après le retour normal de `transmettre`.

`NotificateurSMS::destinataireValide` vérifie le préfixe `+227`, la longueur attendue et la présence de huit chiffres ASCII. Sa méthode `transmettre` affiche le SMS tronqué. La fonction auxiliaire `prefixeUtf8` évite de couper un caractère accentué au milieu de ses octets UTF-8 ; elle compte les points de code, ce qui correspond mieux à la limite de 160 caractères que compter simplement les octets.

`NotificateurCourriel::destinataireValide` applique le contrôle minimal demandé. `transmettre` mémorise le destinataire et affiche le message. `accuseRecu` renvoie vrai si le destinataire interrogé correspond au dernier courriel transmis ; c’est une simulation pédagogique, non une confirmation réelle d’un fournisseur.

### `src/main.cpp` — démonstration du polymorphisme

Le `std::vector<std::unique_ptr<Notificateur>>` possède des objets de types concrets différents derrière le même type de base. La fonction locale `tenterEnvoi` reçoit une référence à `Notificateur` et appelle la même méthode `envoyer` pour les deux canaux. Les envois invalides sont interceptés et expliqués sans arrêter le programme.

La boucle des statistiques traite uniformément tous les canaux. La boucle suivante applique `dynamic_cast` vers l’interface `AvecAccuseReception` : si le cast réussit, le canal possède cette capacité et l’accusé peut être vérifié ; sinon, l’interface n’est pas prise en charge. L’appel à `get()` récupère ici un pointeur observateur depuis le `unique_ptr`, sans transférer la propriété.

### `tests/test_notificateur.cpp` — vérifications automatiques

Les assertions vérifient les envois réussis, le rejet d’un message vide et d’un numéro mal formé, ainsi que le fait que les erreurs ne sont pas comptées. Elles vérifient aussi l’accusé simulé du courriel et le succès/échec du `dynamic_cast` selon le canal. Un cas UTF-8 vérifie qu’un « é » n’est pas coupé par la limite du SMS.

### `Makefile` — compilation reproductible

Le Makefile utilise `g++`, le standard C++20 et des avertissements de compilation utiles (`-Wall`, `-Wextra`, `-Wpedantic`, `-Wconversion`, `-Wshadow`). Il crée ses exécutables dans `build/`.

## Compiler et exécuter

Depuis le dossier du projet :

```bash
make
./build/tp13_notifications
```

Pour compiler et lancer les tests :

```bash
make check
```

Pour ne lancer que les tests :

```bash
make test
```

Pour supprimer les exécutables compilés :

```bash
make clean
```

Le projet est prévu pour GCC 13.3.0 et C++20. Le corrigé du PDF utilise notamment `std::println` (C++23) ; cette version conserve le même résultat pédagogique en utilisant `std::cout` et `std::cerr`, afin de compiler avec l’environnement GCC 13/C++20.

## Résultat attendu

On doit obtenir deux transmissions réussies, deux erreurs de validation et les compteurs `SMS : 1 envoi(s)` et `Courriel : 1 envoi(s)`. Le canal SMS annonce qu’il ne prend pas en charge les accusés ; le canal Courriel donne `reçu = true` pour l’adresse qui vient de recevoir le message simulé.

## Limite par rapport au fil rouge UIN-Campus

Les pages 26 à 34 du PDF décrivent aussi une évolution plus vaste du fil rouge UIN-Campus (classe `Personne`, `ModeEvaluation`, notes, UE, promotion). Elle dépend des fichiers précédents du projet UIN-Campus, qui ne sont pas inclus dans le PDF ni disponibles dans ce dossier. Cette livraison réalise intégralement l’exercice autonome de notifications ; elle ne prétend pas intégrer les évolutions du fil rouge sans leurs sources.
