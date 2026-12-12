# CY-CrashTech - Analyse Statistique et Visualisation des Données d'Accidents

## Présentation

Ce projet consiste en le développement d'une application en langage C dédiée à l'analyse, la structuration et la visualisation de données d'accidents de la route sur une période de vingt ans (2005-2024).

L'application repose sur trois modes de traitement indépendants, chacun optimisé par une structure de données adaptée aux opérations demandées :

* **`YEAR_DATA` (Tableau statique) :** regroupe les statistiques annuelles (nombre total d'accidents et répartition des victimes selon la gravité) de 2005 à 2024 dans un tableau de 20 cases permettant un accès direct en $O(1)$.
* **`AGE_DATA` (Liste chaînée triée) :** calcule l'âge de chaque victime au moment de l'accident, trie les effectifs par âge croissant et affiche une pyramide des âges en pourcentages filtrable par genre et par type d'usager.
* **`CRASH_DATA` (Arbre AVL & Listes chaînées imbriquées) :** indexe chaque accident unique dans un arbre binaire de recherche équilibré (AVL) pour une recherche rapide en $O(\log n)$, en reliant chaque accident à la liste chaînée de ses véhicules et de leurs victimes.

---

## Fonctionnalités supplémentaires et améliorations

En plus des fonctionnalités de base, plusieurs améliorations ont été intégrées pour rendre l'application plus lisible et plus robuste :

* **Interface terminal colorée :** utilisation de séquences d'échappement ANSI pour mettre en couleur les menus, les titres et les résultats afin de faciliter la lecture dans le terminal.
* **Pyramide des âges personnalisée :** refonte visuelle des barres de pourcentage dans le mode `AGE_DATA` (remplacement des caractères `#` classiques par un affichage graphique coloré plus lisible).
* **Robustesse des saisies clavier (`utils.c`) :** implémentation d'une fonction `lire_entier` qui vérifie les bornes attendues et vide automatiquement le tampon d'entrée (`stdin`) pour éviter toute boucle infinie en cas de saisie invalide (lettres, caractères spéciaux, valeurs hors limites).
* **Gestion stricte de la mémoire :** libération complète de toutes les allocations dynamiques avant la fermeture du programme (`liberer_liste` pour la liste chaînée et `liberer_avl` en parcours postfixe pour l'arbre AVL et ses listes imbriquées).

---

## Auteurs

* **Safa**
* **Diego**
* **Titouan**

---

## Architecture du projet

* `main.c` : point d'entrée du programme, vérifie les arguments en ligne de commande, ouvre le fichier CSV et lance le mode demandé.
* `csv.h` / `csv.c` : lecture et découpage ligne par ligne du fichier CSV dans une structure `Ligne`.
* `utils.h` / `utils.c` : fonctions utilitaires partagées (saisie sécurisée d'entiers au clavier).
* `year_data.h` / `year_data.c` : gestion du mode `YEAR_DATA` (tableau statique et affichage des bilans annuels).
* `age_data.h` / `age_data.c` : gestion du mode `AGE_DATA` (liste chaînée triée, filtres croisés et pyramide des âges).
* `avl.h` / `avl.c` : gestion de l'arbre AVL (rotations simples et doubles, équilibrage et libération mémoire).
* `crash_data.h` / `crash_data.c` : gestion du mode `CRASH_DATA` (construction de l'arbre, recherche et affichage détaillé d'un accident).
* `Makefile` : automatisation de la compilation (`gcc -Wall -Wextra -std=c11 -O2`).

---

## Compilation

Depuis la racine du projet dans un terminal (Linux ou macOS) :

```bash
make
```

*(Note : Si vous ne disposez pas de l'outil `make`, vous pouvez compiler manuellement avec la commande `gcc -Wall -Wextra -std=c11 -O2 *.c -o crashTech`.)*

Cette commande génère l'exécutable `./crashTech`. Pour supprimer les fichiers objets (`.o`) et l'exécutable :

```bash
make clean
```

---

## Utilisation

Le programme prend en argument le **mode d'analyse** suivi du **chemin vers le fichier `.csv`** à traiter :

```bash
./crashTech <MODE> <fichier.csv>
```

* **Statistiques par année (`YEAR_DATA`) :**
  ```bash
  ./crashTech YEAR_DATA cy_crash_tech_small_sorted.csv
  ```
  Demande une année entre `2005` et `2024` (`0` pour quitter) et affiche le nombre d'accidents ainsi que le détail des victimes (indemnes, tués, blessés graves, blessés légers).

* **Pyramide des âges (`AGE_DATA`) :**
  ```bash
  ./crashTech AGE_DATA cy_crash_tech_small_sorted.csv
  ```
  Propose l'affichage par genre (Hommes / Femmes) ou par type d'usager (Conducteur / Passager / Piéton), avec la possibilité d'appliquer des filtres croisés (`0` pour quitter).

* **Recherche détaillée d'un accident (`CRASH_DATA`) :**
  ```bash
  ./crashTech CRASH_DATA cy_crash_tech_small_sorted.csv
  ```
  Demande l'année (`2005`–`2024`) et l'identifiant de l'accident (`collision_id`), puis affiche tous les véhicules impliqués ainsi que le détail de leurs victimes (`0` pour quitter).
