
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#include "fichier.h"
#include "etudiant.h"

static int convertir_entier(const char *texte, int *valeur)
{
    char *fin;

    errno = 0;
    long resultat = strtol(texte, &fin, 10);

    if (texte == fin || *fin != '\0' ||
        errno == ERANGE ||
        resultat < 0 || resultat > 2147483647L) {
        return 0;
    }

    *valeur = (int)resultat;
    return 1;
}

static int convertir_double(const char *texte, double *valeur)
{
    char *fin;

    errno = 0;
    double resultat = strtod(texte, &fin);

    if (texte == fin || *fin != '\0' ||
        errno == ERANGE) {
        return 0;
    }

    *valeur = resultat;
    return 1;
}

int lire_csv(const char *path, Etudiant **etudiants, int *nb_etudiants)
{
    if (path == NULL || etudiants == NULL || nb_etudiants == NULL) {
        return 0;
    }

    *etudiants = NULL;
    *nb_etudiants = 0;

    FILE *fichier = fopen(path, "r");

    if (fichier == NULL) {
        perror("Erreur ouverture fichier CSV");
        return 0;
    }

    char ligne[256];

    if (fgets(ligne, sizeof(ligne), fichier) == NULL) {
        printf("Erreur : fichier CSV vide.\n");
        fclose(fichier);
        return 0;
    }

    ligne[strcspn(ligne, "\r\n")] = '\0';

    if (strcmp(ligne, "id;nom;note1;note2;note3;note4") != 0) {
        printf("Erreur : format de l'en-tete CSV invalide.\n");
        fclose(fichier);
        return 0;
    }

    int capacite = 4;

    Etudiant *tableau = malloc(capacite * sizeof(Etudiant));

    if (tableau == NULL) {
        printf("Erreur d'allocation memoire.\n");
        fclose(fichier);
        return 0;
    }

    int compteur = 0;
    int succes = 1;

    while (fgets(ligne, sizeof(ligne), fichier) != NULL) {

        ligne[strcspn(ligne, "\r\n")] = '\0';

        if (ligne[0] == '\0') {
            continue;
        }

        char *element = strtok(ligne, ";");

        Etudiant e;

        if (element == NULL || !convertir_entier(element, &e.id)) {
            succes = 0;
            break;
        }

        element = strtok(NULL, ";");

        if (element == NULL || strlen(element) >= sizeof(e.nom)) {
            succes = 0;
            break;
        }

        strcpy(e.nom, element);

        if (e.nom[0] == '\0') {
            succes = 0;
            break;
        }

        for (int i = 0; i < NB_NOTES_MAX; i++) {

            element = strtok(NULL, ";");

            if (element == NULL ||
                !convertir_double(element, &e.notes[i]) ||
                e.notes[i] < 0.0 ||
                e.notes[i] > 20.0) {
                succes = 0;
                break;
            }
        }

        if (!succes) {
            break;
        }

        if (strtok(NULL, ";") != NULL) {
            succes = 0;
            break;
        }

        if (compteur == capacite) {

            capacite *= 2;

            Etudiant *temp = realloc(
                tableau,
                capacite * sizeof(Etudiant)
            );

            if (temp == NULL) {
                succes = 0;
                break;
            }

            tableau = temp;
        }

        tableau[compteur] = e;
        compteur++;
    }

    if (ferror(fichier)) {
        succes = 0;
    }

    fclose(fichier);

    if (!succes) {
        printf("Erreur : donnees CSV invalides ou memoire insuffisante.\n");
        free(tableau);
        return 0;
    }

    *etudiants = tableau;
    *nb_etudiants = compteur;

    return 1;
}

int ecrire_csv(const char *path, const Etudiant *etudiants, int nb_etudiants)
{
    if (path == NULL || (etudiants == NULL && nb_etudiants > 0) ||
        nb_etudiants < 0) {
        return 0;
    }

    FILE *fichier = fopen(path, "w");

    if (fichier == NULL) {
        perror("Erreur creation fichier resultats");
        return 0;
    }

    fprintf(
        fichier,
        "id;nom;note1;note2;note3;note4;moyenne;mention\n"
    );

    for (int i = 0; i < nb_etudiants; i++) {

        if (!ecrire_etudiant_csv(fichier, &etudiants[i])) {
            fclose(fichier);
            return 0;
        }
    }

    if (fclose(fichier) != 0) {
        return 0;
    }

    return 1;
}
