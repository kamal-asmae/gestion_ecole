
#include <stdio.h>
#include <stdlib.h>

#include "etudiant.h"
#include "fichier.h"

int main(void)
{
    Etudiant *etudiants = NULL;
    int nb_etudiants = 0;

    const char *fichier_entree = "data/etudiants.csv";
    const char *fichier_sortie = "data/resultats.csv";

    if (!lire_csv(fichier_entree, &etudiants, &nb_etudiants)) {
        printf("Echec de lecture du fichier CSV.\n");
        return 1;
    }

    if (!ecrire_csv(fichier_sortie, etudiants, nb_etudiants)) {
        printf("Echec de creation du fichier resultats.\n");
        free(etudiants);
        return 1;
    }

    free(etudiants);

    printf("Traitement termine avec succes.\n");
    printf("Nombre d'etudiants traites : %d\n", nb_etudiants);
    printf("Resultats enregistres dans : %s\n", fichier_sortie);

    return 0;
}
