#include <stdio.h>
#include "Voyant.h"

entrees *iovoyant;
int shmidvoyant;

void voyant_initialiser(void) {
    iovoyant = acces_memoire(&shmidvoyant);
    if (iovoyant == NULL) 
        printf("Erreur pas de mem sh\n");
}

void set_dispo(led c_3alim) {
    iovoyant->led_dispo = c_3alim;
}

void set_charge(led c_3alim) {
    iovoyant->led_charge = c_3alim;
}

void set_defaut(led c_3alim) {
    iovoyant->led_defaut = c_3alim;
}

void set_prise(led c_3alim) {
    iovoyant->led_prise = c_3alim;
}
led voyant_dispo()
{return iovoyant->led_dispo;}


