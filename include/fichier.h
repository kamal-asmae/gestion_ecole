
#ifndef FICHIER_H
#define FICHIER_H

#include "etudiant.h"

int lire_csv(const char *path, Etudiant **etudiants, int *nb_etudiants);

int ecrire_csv(const char *path, const Etudiant *etudiants, int nb_etudiants);

#endif
