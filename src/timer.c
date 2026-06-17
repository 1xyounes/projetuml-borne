#include "timer.h"
#include <stdio.h>

entrees *iotimer;
int shmidtimer;
int depart_date;

void timer_initialiser() {
    iotimer = acces_memoire(&shmidtimer);
    if (iotimer == NULL)
        printf("Erreur : pas de memoire partagee\n");
}

void timer_raz() {
    depart_date = iotimer->timer_sec;
}

int timer_valeur() {
    int val;
    val = iotimer->timer_sec - depart_date;
    return val;
}
