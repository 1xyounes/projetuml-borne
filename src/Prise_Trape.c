#include <unistd.h>
#include <stdio.h>
#include <donnees_borne.h>
#include <memoire_borne.h>
#include "Prise_Trape.h"
#include "Voyant.h"

entrees *iotrappe;
int shmidtrappe;

void prise_initialiser(void) {
    iotrappe = acces_memoire(&shmidtrappe);
    if (iotrappe == NULL) 
        printf("Erreur pas de mem sh\n");
}

void trappe_deverouiller() {
    extern void set_trappe(led c_3alim);
    set_trappe(VERT);
}

void trappe_verouiller() {
    extern void set_trappe(led c_3alim);
    set_trappe(ROUGE);
}

void reset_prise() {
    extern void set_prise(led c_3alim);
    set_prise(OFF);
}

void set_trappe(led c_3alim) {
    iotrappe->led_trappe = c_3alim;
}
