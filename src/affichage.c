#include <stdio.h>
#include "affichage.h"

/* Efface l'ecran de la console. */
void clear_screen(void) {
    /* Sequence d'echappement ANSI : efface l'ecran et repositionne le curseur. */
    printf("\033[2J\033[H");
}

/* Affiche un message a l'utilisateur sur l'ecran de la borne. */
void draw_screen(const char *message) {
    clear_screen();
    printf(">> %s\n", message);
    fflush(stdout);
}
