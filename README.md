# Gestionnaire de Calendrier en C (Export iCalendar `.ics`)

Bibliothèque modulaire écrite en **C11** permettant de manipuler des dates, des événements et des calendriers complets, avec détection de conflits horaires, tri chronologique et export au format standard **iCalendar (`.ics` / VCALENDAR 2.0)**.

---

## Fonctionnalités principales

* **Validation et calcul de dates (`date`) :** Vérification complète de validité (durée des mois, années bissextiles, bornes horaires), comparaison chronologique, appartenance à un intervalle, détection de chevauchements et formatage `YYYYMMDDTHHMM`.
* **Gestion d'événements (`evenement`) :** Création sécurisée avec copie dynamique du titre, vérification de cohérence temporelle (`début <= fin`), accesseurs dédiés et libération mémoire propre.
* **Gestion de calendrier (`calendrier`) :** Ajout d'événements avec contrôle d'unicité des titres et prévention des chevauchements horaires, suppression par période, affichage formaté et destruction complète.
* **Tri chronologique (`trieurcalendrier`) :** Tri sur place des événements du calendrier par date de début en $O(n \log n)$ via `qsort`.
* **Export iCalendar (`.ics`) :** Génération de fichiers compatibles avec les clients calendrier standards (`BEGIN:VCALENDAR`, `VERSION:2.0`, `VEVENT`, `SUMMARY`, `DTSTART`, `DTEND`).

---

## Architecture du projet

Le projet sépare strictement les interfaces (`header/`) et les implémentations (`code/`), avec compilation automatisée via `Makefile` :

| Fichier | Rôle |
| :--- | :--- |
| `header/date.h` & `code/date.c` | Structure `sDate`, validation (bissextiles), comparaisons, chevauchements et formatage. |
| `header/evenement.h` & `code/evenement.c` | Type opaque `tEvenement`, allocation/copie dynamique du titre et gestion mémoire. |
| `header/calendrier.h` & `code/calendrier.c` | Liste chaînée `tCalendrier`, insertion sans conflit, suppression par période et export `.ics`. |
| `header/trieurcalendrier.h` & `code/trieurcalendrier.c` | Tri chronologique d'un calendrier via tableau temporaire et `qsort`. |
| `code/testcalendrier.c` | Suite complète de tests unitaires automatisés (macro `CHECK`). |
| `Makefile` | Compilation modulaire (`build/`), exécution des tests et nettoyage. |

---

## Choix techniques et structures de données

* **Compilation stricte :** Compilé avec `gcc -std=c11 -pedantic -Wall -Wextra` pour garantir la portabilité et l'absence d'avertissements.
* **Encapsulation (Type opaque) :** La définition de `struct sEvenement` est masquée dans `evenement.c`, forçant l'utilisation des accesseurs (`Titre`, `Debut`, `Fin`) et garantissant l'intégrité des données.
* **Gestion mémoire rigoureuse :** Copie profonde (`malloc` + `strcpy`) des chaînes de caractères, contrôle systématique des allocations, libération récursive de la liste chaînée et réinitialisation des pointeurs à `NULL` après destruction pour éviter les pointeurs pendants (*dangling pointers*).
* **Liste chaînée & Tri efficace :** Le calendrier est implémenté sous forme de liste simplement chaînée pour faciliter les insertions et suppressions par période ; le tri transfère temporairement les pointeurs d'événements dans un tableau contigu pour exploiter `qsort` de la bibliothèque standard.

---

## Compilation et utilisation

**Prérequis :** `gcc` et `make` (Linux / WSL / macOS).

1. **Compiler le projet :**
   ```bash
   make
   ```

2. **Lancer la suite de tests unitaires :**
   ```bash
   make test
   ```
   *(Exécute le binaire `./testcalendrier` qui valide les dates, les événements, les règles anti-doublons/chevauchements, le tri, la suppression par période et le contenu généré d'un fichier `.ics`.)*

3. **Nettoyer les fichiers compilés :**
   ```bash
   make clean
   ```