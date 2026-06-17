#include <stdio.h>
#include "Bouton.h"

entrees *iobouton;
int shmidbouton;

void bouton_initialiser(void) {
    iobouton = acces_memoire(&shmidbouton);
    if (iobouton == NULL)
        printf("Erreur pas de mem sh\n");
}

int Bouton_GetBoutonCharge(void) {
    return iobouton->bouton_charge;
}

int Bouton_GetBoutonStop(void) {
    return iobouton->bouton_stop;
}

void bouton_reset_bouton_charge() {
    iobouton->bouton_charge = 0;
}

void bouton_reset_bouton_stop() {
    iobouton->bouton_stop = 0;
}
