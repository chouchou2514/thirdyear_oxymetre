# 🩺 Projet Oxymètre de Pouls - ISEN

Ce projet a été réalisé en binôme en milieu de 3ème année d'école d'ingénieur. L'objectif est de concevoir un logiciel de traitement de signal capable de calculer le taux de saturation en oxygène ($SpO_2$) et le rythme cardiaque (BPM) à partir de signaux bruts.

**Auteurs :** Cécilia Prétot & Asma Rassil  
**Date :** 07/03/2025

---

## 📝 Présentation du projet
Le projet repose sur l'analyse de données photopléthysmographiques (PPG). Le flux de données est traité en langage C pour garantir la rapidité des calculs de filtrage, tandis qu'une interface graphique en Python permet de visualiser les résultats en temps réel.

### Fonctionnement global :
1. **Traitement (C)** : Lecture du fichier `log1.dat`, filtrage numérique et calculs de mesure.
2. **Communication** : Les résultats calculés sont écrits dynamiquement dans un fichier `data.txt`.
3. **Visualisation (Python)** : L'interface lit `data.txt` pour afficher les graphiques et les constantes vitales.

---

## 📂 Organisation des fichiers

### Cœur du système (Langage C)
* `main.c` : Point d'entrée principal qui orchestre la lecture, le filtrage et l'affichage.
* `fir.c / .h` : Implémentation du filtre à Réponse Impulsionnelle Finie (FIR).
* `iir.c / .h` : Implémentation du filtre à Réponse Impulsionnelle Infinie (IIR).
* `mesure.c / .h` : Algorithmes de calcul du $SpO_2$ (via le ratio des amplitudes AC/DC) et détection du pouls.
* `fichiers.c / .h` : Gestion de la lecture des fichiers de données brutes.
* `affichage.c / .h` : Envoi des données vers le fichier de sortie `data.txt`.
* `define.h` : Définitions des structures de données et des constantes du projet.

### Tests et Interface
* `autotests.c` : Fichiers fournis pour valider mathématiquement les filtres.
* `interface.py` : Interface graphique (fournie par l'enseignant) utilisant PySide6.
* `log1.dat` : Jeu de données capteurs brutes pour les tests.

---

## 🛠️ Compilation et Lancement

Le projet utilise un **Makefile** pour simplifier la gestion des exécutables.

Ouvrez un terminal et utilisez les commandes suivantes :
```bash
# Pour compiler le programme principal (ox)
make ox

# Pour compiler les autotests de validation
make oxtest

# Pour nettoyer les fichiers temporaires (.o et exécutables)
make clean
