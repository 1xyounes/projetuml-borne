#include <stdio.h>
#include <memoire_borne.h>
#include <donnees_borne.h>
#include "lecteurcarte.h"
#include "Voyant.h"
#include "Bouton.h"
#include "Generateur_Save.h"
#include "Prise_Trape.h"
#include "timer.h"
#include "Base_Donnee.h"

int main() {
    prise_initialiser();
    voyant_initialiser();
    bouton_initialiser();
    timer_initialiser();
    generateuresave_initialiser();
    lecteurcarte_initialiser();

    while (1) {
        lecteurcarte_lire_carte();
    }

    return 0;
}
