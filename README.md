# Simulation Parallèle du Jeu de la Vie (HPC)

Ce projet implémente une version hautement parallélisée du célèbre automate cellulaire "Jeu de la Vie" de Conway, conçue pour s'exécuter sur des architectures à mémoire distribuée. 

## Contexte
Projet réalisé dans le cadre du Master en Calcul de Haute Performance et Simulation (CHPS) à l'Université de Perpignan Via Domitia (UPVD), l'objectif etant de démontrer la maîtrise de la distribution de charge et des entrées/sorties parallèles.

## Architecture Technique

1. **Moteur de Calcul (C & MPI) :** - Decoupage de la grille en sous-domaines
   - Échange des cellules fantomes entre les processus frontaliers via `MPI_Sendrecv`.
   - **Pipeline d'exportation :** Utilisation de **MPI-IO** (`MPI_File_write_at_all`) pour écrire les résultats de tous les processus simultanément et de manière synchronisée dans un fichier binaire brut (`simulation.bin`), évitant ainsi les goulots d'étranglement liés aux I/O.

2. **Moteur de Visualisation (Python) :**
   - Script léger utilisant `NumPy` pour lire le dump binaire
   - Animation générée via `Matplotlib` pour visualiser l'évolution des générations.

## Instructions d'exécution

**1. Compilation du code C :**
\`\`\`bash
mpicc -g -Wall -o game_of_life game_of_life.c
\`\`\`

**2. Lancement de la simulation (ex: sur 4 cœurs) :**
\`\`\`bash
mpiexec --oversubscribe -n *nb de processus* ./game_of_life
\`\`\`

**3. Visualisation des résultats :**
\`\`\`bash
python visualisation.py
\`\`\`