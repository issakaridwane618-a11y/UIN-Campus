# TP 20 — Import et export CSV des notes

## Contenu
- `main.cpp` : solution complète du TP.
- `CMakeLists.txt` : configuration de compilation C++23.

## Compilation

Avec GCC 14+ :

```bash
g++ -std=c++23 -Wall -Wextra -Wpedantic -O2 main.cpp -o tp20
./tp20
```

Ou avec CMake :

```bash
cmake -S . -B build
cmake --build build
./build/tp20
```

Le programme crée `notes_inf201.csv` dans le répertoire courant. Il écrit trois notes valides, ajoute trois lignes volontairement invalides, puis relit le fichier et affiche les notes valides ainsi que les erreurs avec leurs numéros de ligne.

## Fonctionnement

- Le fichier est écrit en mode binaire avec un BOM UTF-8 et l'en-tête `matricule;nom;ue;note`.
- Les champs contenant `;`, `"` ou un retour à la ligne sont entourés de guillemets ; un guillemet interne est doublé.
- Les notes sont écrites avec deux décimales et une virgule.
- L'écriture passe par un fichier temporaire `.tmp`, vérifié avant le renommage.
- La lecture retire le BOM, accepte les fins de ligne Windows, vérifie l'en-tête et analyse les lignes individuellement.
- Les lignes incorrectes sont conservées dans le rapport d'erreurs sans empêcher la lecture des autres lignes.

## Réponses aux questions du TP

1. **Pourquoi ouvrir les fichiers en mode binaire alors qu'il s'agit de texte ?**  
   Pour produire et lire exactement les mêmes octets sur tous les systèmes. En mode texte, certains systèmes, notamment Windows, convertissent les fins de ligne `\n` en `\r\n`. La lecture retire donc explicitement le `\r` final afin d'accepter les fichiers Windows.

2. **Pourquoi l'en-tête inattendu lève-t-il une exception, alors que les lignes invalides sont seulement collectées ?**  
   Un en-tête inattendu indique que le fichier n'est pas au format attendu : poursuivre l'analyse n'a pas de sens, c'est une erreur globale. Une ligne invalide est une erreur locale ; on peut la signaler et conserver les autres lignes valides.

3. **Que se passerait-il si le programme s'arrêtait brutalement au milieu de `ecrireCsv` ?**  
   Le fichier temporaire pourrait être incomplet, mais l'ancien fichier cible resterait intact puisque le renommage n'a lieu qu'après la fin et la vérification de l'écriture.

4. **Le fichier s'ouvre-t-il correctement dans Excel en français ? Pourquoi ?**  
   Oui, normalement : le BOM signale l'encodage UTF-8, le point-virgule est le séparateur courant des CSV en configuration française, et la virgule décimale permet à Excel de reconnaître les notes comme des nombres.

## Remarque technique

Le renommage atomique d'un fichier temporaire vers la destination dépend du système de fichiers et du système d'exploitation. Sur certains systèmes, remplacer un fichier cible déjà existant peut nécessiter une stratégie spécifique. La version du TP utilise `std::filesystem::rename` et signale proprement l'échec au lieu de prétendre que l'enregistrement a réussi.
