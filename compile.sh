#!/bin/bash
# compile.sh - Script de compilation pour le projet Borne de Recharge

echo "========================================="
echo "Compilation du projet Borne de Recharge"
echo "========================================="

FICHIERS=(
    "affichage.c" "Base_Donnee.c" "Bouton.c" "Generateur_Save.c"
    "lecteurcarte.c" "Prise_Trape.c" "timer.c" "Voyant.c" "borne.c"
)

for fichier in "${FICHIERS[@]}"; do
    if [ -f "src/$fichier" ]; then
        echo "  Compilation de src/$fichier"
        gcc -Wall -O -g -Iinclude -c "src/$fichier" -o "src/${fichier%.c}.o" || { echo "  ERREUR: $fichier"; exit 1; }
    else
        echo "  FICHIER MANQUANT: src/$fichier"; exit 1
    fi
done

echo "Création de l'exécutable 'borne'..."
gcc -Wall -O -g -Iinclude -o borne \
    src/affichage.o src/Base_Donnee.o src/Bouton.o src/Generateur_Save.o \
    src/lecteurcarte.o src/Prise_Trape.o src/timer.o src/Voyant.o src/borne.o \
    -lsmartcard_borne_x64 && echo "COMPILATION REUSSIE ! Pour exécuter : ./borne"
