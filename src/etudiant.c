#include "etudiant.h"
#include <stdio.h>
#include "stats.h"

void afficher_etudiant(const Etudiant *e) {
    printf("ID: %d\n", e->id);
    printf("Nom: %s\n", e->nom);
    printf("Notes: ");
    for (int i = 0; i < NB_NOTES_MAX; i++) {
        printf("%.2f ", e->notes[i]);
    }
    double moyenne = calculer_moyenne(e->notes, NB_NOTES_MAX);
    const char *mention = determiner_mention(moyenne);
    
    printf("\nMoyenne: %.2f\n", moyenne);
    printf("Mention: %s\n", mention);
}