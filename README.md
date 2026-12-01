### **Description de la modification — Gestion des étudiants avec fichiers CSV**

La modification apportée au projet consiste à automatiser la gestion des données des étudiants à travers des fichiers CSV.

Auparavant, les informations des étudiants étaient directement initialisées dans le programme principal (`main.c`). Désormais, les données sont récupérées depuis un fichier externe nommé `etudiants.csv`, ce qui permet de modifier ou d'ajouter des étudiants sans intervenir directement dans le code source.

Le programme suit ensuite plusieurs étapes :

1. **Lecture des données :** récupération des identifiants, des noms et des notes depuis le fichier `etudiants.csv`.
2. **Allocation dynamique :** stockage des étudiants dans un tableau dont la capacité peut évoluer selon le nombre d'étudiants présents dans le fichier.
3. **Traitement statistique :** calcul automatique de la moyenne de chaque étudiant et détermination de sa mention.
4. **Génération des résultats :** création automatique d'un fichier `resultats.csv` contenant les informations initiales ainsi que les moyennes et les mentions calculées.
5. **Gestion de la mémoire :** libération de l'espace mémoire utilisé après le traitement avec `free()`.

Cette modification introduit également un nouveau module `fichier.c`, accompagné de son fichier d'en-tête `fichier.h`, chargé de gérer la lecture et l'écriture des fichiers CSV.