#include <stdio.h>
#include "Base_Donnee.h"

/*
 * Authentifie un numero de carte en le recherchant dans la base
 * de donnees des clients (fichier clients.txt).
 * Retourne 1 si le numero est trouve (client autorise), 0 sinon.
 */
int base_donnee_authentifier(int num) {
    FILE *f = fopen("clients.txt", "r");
    if (f == NULL) {
        return 0;
    }

    int n;
    int trouve = 0;
    while (fscanf(f, "%d", &n) == 1) {
        if (n == num) {
            trouve = 1;
            break;
        }
    }

    fclose(f);
    return trouve;
}
