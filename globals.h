#ifndef GLOBALS_H
#define GLOBALS_H

#include "menu.h"

// Constantes globales
#define NB_BOUTONS_MENU 1
#define NB_BOUTONS_PERSOS 4
#define NB_BOUTONS (NB_BOUTONS_MENU + NB_BOUTONS_PERSOS + NB_BOUTONS_NIVEAUX + NB_BOUTONS_MAP)
#define NB_BACKGROUND 7
#define NB_BOUTONS_MAP 4
#define NB_PERSOS 2
#define NB_NIVEAUX 3
#define NB_BOUTONS_NIVEAUX 4
#define NB_LABYRINTHES 3
// globals.h
#define WINDOW_MENU_WIDTH 1600
#define WINDOW_MENU_HEIGHT 1000
#define WINDOW_TITLE "Maze of Gold"

// Variables globales
extern int son_on;
extern int etat_ecran;
extern int perso_courant;
extern int niveau_courant;
extern int map_courante;

extern char* sprites_noms[NB_PERSOS];
extern const char* niveaux_noms[NB_NIVEAUX];
extern const char* map_noms[NB_LABYRINTHES];
extern char* sprites_paths[NB_PERSOS];
extern char* labyrinth_paths[NB_LABYRINTHES];

#endif