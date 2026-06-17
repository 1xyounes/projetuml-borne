# Borne de Recharge Électrique — Simulateur en C

Projet universitaire de **conception de systèmes** réalisé en **Master 1 ISTR** (Ingénierie des Systèmes Temps Réel) à l'Université de Toulouse (UT3 Paul Sabatier), Département EEA — Faculté Sciences et Ingénierie, année 2025‑2026.

Le projet consiste à concevoir et implémenter un **simulateur logiciel d'une borne de recharge pour véhicules électriques**, depuis l'analyse des besoins jusqu'au codage en C, en suivant une démarche d'ingénierie système basée sur l'UML (diagramme de contexte, cas d'utilisation, séquence, classe, collaboration, machine à états).

## Auteurs

- Younes BOUZATEUR
- Ahmed CHALLAL

## Fonctionnalités

- **Lecture de badge** : identification de l'utilisateur via un lecteur de carte RFID.
- **Authentification client** : vérification du numéro de carte dans la base (`clients.txt`).
- **Gestion des voyants** : LEDs d'état (disponible, charge, défaut, prise).
- **Contrôle prise / trappe** : verrouillage et déverrouillage de la trappe, pilotage de la prise.
- **Générateur PWM** (`Generateur_Save`) : déroulé de la charge modélisé par une machine à états.
- **Timer** : suivi de la durée des sessions.
- **Boutons** : « charge » et « stop ».
- **Affichage** : messages console destinés au client.

## Déroulé du fonctionnement

1. La borne affiche un message d'accueil et attend l'insertion d'une carte.
2. Le numéro lu est authentifié contre `clients.txt`.
3. Si autorisé : le voyant charge clignote, l'utilisateur appuie sur « charge », puis la séquence de recharge se déroule (génération PWM, gestion des contacteurs AC, machine à états A→E).
4. Une fois la batterie chargée (ou sur appui « stop »), l'utilisateur se ré-authentifie pour reprendre le véhicule.
5. Si la carte est inconnue : le voyant défaut clignote en rouge et la borne attente le retrait de la carte.

## Structure du dépôt

```
.
├── src/                  # Fichiers source (.c)
│   ├── borne.c           # Programme principal
│   ├── lecteurcarte.c    # Lecture carte et déroulé de session
│   ├── Base_Donnee.c     # Authentification (clients.txt)
│   ├── Bouton.c          # Boutons charge / stop
│   ├── Voyant.c          # Voyants LED
│   ├── Prise_Trape.c     # Prise et trappe
│   ├── Generateur_Save.c # Générateur PWM (machine à états)
│   ├── timer.c           # Timer
│   └── affichage.c       # Affichage console
├── include/              # En-têtes (.h)
├── docs/                 # Rapport de conception (PDF, diagrammes UML)
├── clients.txt           # Numéros de carte autorisés
├── Makefile              # Compilation automatisée
├── compile.sh            # Compilation alternative (bash)
└── README.md
```

## Compilation

### Dépendances

Le projet repose sur une bibliothèque et des en‑têtes fournis par l'environnement de TP (non inclus dans ce dépôt) :

- Bibliothèque : `libsmartcard_borne_x64`
- En‑têtes : `donnees_borne.h`, `memoire_borne.h`, `lcarte.h`

Ces éléments doivent être présents dans le chemin d'inclusion et d'édition de liens.

### Méthode 1 — Makefile

```bash
make clean
make
```

### Méthode 2 — Script

```bash
chmod +x compile.sh
./compile.sh
```

## Exécution

```bash
./borne
```

## Documentation

Le rapport complet de conception (analyse des besoins, diagrammes UML, machine à états, contrats types, implémentation commentée) est disponible dans `docs/conception_de_systemes_BOUZATEUR_CHALLAL.pdf`.

## Contexte académique

Module *Conception de systèmes*, Master 1 ISTR, UT3 Paul Sabatier — Janvier 2026.
