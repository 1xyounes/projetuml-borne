#include <unistd.h>
#include <stdio.h>
#include "lecteurcarte.h"
#include <lcarte.h>
#include "Voyant.h"
#include "Bouton.h"
#include "Prise_Trape.h"
#include "timer.h"
#include "Generateur_Save.h"
#include "Base_Donnee.h"
#include "affichage.h"

void lecteurcarte_initialiser() {
     initialisations_ports();
}

void lecteurcarte_lire_carte() {
    
    unsigned short int numero = 0;
	s2:
	s3:
    trappe_verouiller();
    set_dispo(VERT);
    set_defaut(OFF);
    set_charge(OFF);
    draw_screen("BIENVENUE A LA BORNE DE RECHARGE ELECTRIQUE");
    sleep(2);
    draw_screen("VEUILLEZ INSÉRER VOTRE CARTE");
    sleep(2);
    attente_insertion_carte();
    
    if(carte_inseree() && voyant_dispo() == VERT) {
        draw_screen("EN COURS D'AUTHENTIFICATION");}
        numero = lecture_numero_carte();
        sleep(2); 
        
        if(base_donnee_authentifier(numero) == 1) {
        draw_screen("AUTHENTIFIÉ");
        timer_raz();
        while(timer_valeur() <= 8) {
                if((timer_valeur() % 2 ) == 0) {
                    set_charge(ROUGE);
                } else {
                    set_charge(OFF);
                }
            }
            
            set_charge(ROUGE);
            set_dispo(OFF);
            sleep(2);
            draw_screen("APPUYER SUR CHARGE");
            usleep(200000);
            timer_raz();
            bouton_reset_bouton_charge();
            while(Bouton_GetBoutonCharge() != 1){
                if(timer_valeur() > 60 ){
                set_dispo(VERT);
                goto s3;
                }
            }
            
            set_charge(OFF);
            set_dispo(OFF);

            extern void charger(void);
            extern void reprendre(unsigned short int);
            charger();
            reprendre(numero);
            
            initialisations_ports();
        }
    else {
    draw_screen("NON AUTHENTIFIÉ");
     timer_raz();
        while(timer_valeur() <= 2) {
                if((timer_valeur() % 2 ) == 0) {
                    set_defaut(ROUGE);
                } else {
                    set_defaut(OFF);
                }
            }
    attente_retrait_carte();
    sleep(1);
    goto s2;
    }
}
