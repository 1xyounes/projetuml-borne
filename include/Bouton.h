#ifndef BOUTON_H
#define BOUTON_H

#include <donnees_borne.h>
#include <memoire_borne.h>

void bouton_initialiser(void);
int Bouton_GetBoutonCharge(void);
int Bouton_GetBoutonStop(void);
void bouton_reset_bouton_charge();
void bouton_reset_bouton_stop();

#endif
