#ifndef VOYANT_H
#define VOYANT_H

#include <donnees_borne.h>
#include <memoire_borne.h>

void voyant_initialiser(void);
void set_dispo(led c_3alim);
void set_charge(led c_3alim);
void set_defaut(led c_3alim);
void set_prise(led c_3alim);
led voyant_dispo();


#endif
