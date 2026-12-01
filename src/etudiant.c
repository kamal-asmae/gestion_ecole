
#include <stdio.h>
#include "etudiant.h"
#include "stats.h"

int ecrire_etudiant_csv(FILE *fichier, const Etudiant *e)
{
    if (fichier == NULL || e == NULL) {
        return 0;
    }

    double moyenne = calculer_moyenne(e->notes, NB_NOTES_MAX);

    const char *mention = determiner_mention(moyenne);

    int resultat = fprintf(
        fichier,
        "%d;%s;%.2f;%.2f;%.2f;%.2f;%.2f;%s\n",
        e->id,
        e->nom,
        e->notes[0],
        e->notes[1],
        e->notes[2],
        e->notes[3],
        moyenne,
        mention
    );

    return resultat >= 0;
}
