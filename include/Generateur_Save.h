#ifndef GENERATEUR_SAVE_H
#define GENERATEUR_SAVE_H

#include <unistd.h>
#include <lcarte.h>
#include "donnees_borne.h"

void generateuresave_initialiser();
void generer_PWM(pwm u);
void charger();
void fermerAC();
void ouvrirAC();
void reprendre(unsigned short int numero);

#endif
