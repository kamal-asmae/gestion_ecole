
#ifndef ETUDIANT_H
#define ETUDIANT_H

#include <stdio.h>

#define NB_NOTES_MAX 4

typedef struct {
    int id;
    char nom[32];
    double notes[NB_NOTES_MAX];
} Etudiant;

int ecrire_etudiant_csv(FILE *fichier, const Etudiant *e);

#endif
