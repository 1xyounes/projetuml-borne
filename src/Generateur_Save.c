#include <unistd.h>
#include <stdio.h>
#include <stdlib.h>
#include "lecteurcarte.h"
#include <lcarte.h>
#include "Base_Donnee.h"
#include "donnees_borne.h"
#include "memoire_borne.h"
#include "Voyant.h"
#include "affichage.h"
#include "Prise_Trape.h"
#include "Bouton.h"

entrees *iogs;
int shmidgs;

void generateuresave_initialiser() {
    iogs = acces_memoire(&shmidgs);
    if (iogs == NULL) {
        printf("Erreur: Impossible d'acceder a la memoire partagee\n");
    }
}

void generer_PWM(pwm u) {
    iogs->gene_pwm = u;
}

void fermerAC() {
    iogs->contacteur_AC = 1;
}

void ouvrirAC() {
    iogs->contacteur_AC = 0;
}

void charger() {

    generer_PWM(DC);
    trappe_deverouiller();
    draw_screen("BRANCHER LE VEHICULE A LA BORNE");
    sleep(2);

    while (iogs->gene_u != 9) {
        usleep(100);
    }
    set_charge(ROUGE);

    draw_screen("BATTERIE EN COURS DE CHARGEMENT");
    sleep(2);

    int i = 0;
    int charge = 0;
    bouton_reset_bouton_stop();
    while (charge == 0) {
        switch (i) {
            case 0:
                if (iogs->gene_u == 9) {
                    i = 1;
                }
                if (Bouton_GetBoutonStop() == 1) {
                    i = 4;
                }
                break;

            case 1:
                trappe_verouiller();
                set_prise(VERT);
                generer_PWM(AC_1K);
                if (Bouton_GetBoutonStop() == 1) {
                    i = 4;
                }
                if (iogs->gene_u == 6) {
                    i = 2;
                }
                break;

            case 2:
                fermerAC();
                generer_PWM(AC_CL);
                if (Bouton_GetBoutonStop() == 1) {
                    i = 4;
                } else {
                    i = 3;
                }
                break;

            case 3:
                if (iogs->gene_u == 9 || Bouton_GetBoutonStop() == 1) {
                    i = 4;
                }
                break;

            case 4:
                ouvrirAC();
                generer_PWM(DC);
                set_charge(VERT);
                charge = 1;
                i = 0;
                clear_screen();
                draw_screen("CHARGEMENT TERMINE");
                sleep(2);
                break;
        }
    }
}

void reprendre(unsigned short int numero) {
    int num = 0;
s1:
    draw_screen("INSERER VOTRE CARTE POUR DEVEROUILLER LE VEHICULE");
    sleep(2);
    attente_insertion_carte();

    if (carte_inseree()) {
        num = lecture_numero_carte();
    }

    if (num == numero) {

        draw_screen("AUTHENTIFIE");
        sleep(2);
        ouvrirAC();
        trappe_deverouiller();
        draw_screen("VOUS POUVEZ DEBRANCHER LE VEHICULE");
        sleep(2);

        while (iogs->gene_u != 12) {
            usleep(100);
        }

        trappe_verouiller();
        set_prise(ROUGE);
        sleep(0.5);
        set_dispo(VERT);
        sleep(0.5);
        set_charge(OFF);
        sleep(0.5);
        set_prise(OFF);
        sleep(0.5);
        generer_PWM(STOP);
        sleep(0.5);
        reset_prise();
        draw_screen("MERCI D'UTILISER NOTRE BORNE, A BIENTOT");
        sleep(2);
    } else {
        draw_screen("NON AUTHENTIFIER");
        set_defaut(ROUGE);
        sleep(1);
        set_defaut(VERT);
        sleep(1);
        draw_screen("RETIRER CARTE");
        attente_retrait_carte();
        goto s1;
    }
}
