#include <stdio.h>
#include "etudiant.h"
#include <stdlib.h>

int main() {
         
     Etudiant e1 = {1, "asmae", {15.50, 18.0, 12.0, 14.0}};
     Etudiant e2 = {2, "kamal", {12.0, 17.0, 14.0, 16.0}};

    afficher_etudiant(&e1);
    afficher_etudiant(&e2);

    return 0;
}