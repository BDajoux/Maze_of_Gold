#include "globals.h"

// Variables d'état globales
int son_on = 1;
int etat_ecran = 0;
int perso_courant = 0;
int niveau_courant = 0;
int map_courante = 0;

// Tableaux de noms globaux
char* sprites_noms[NB_PERSOS] = {
    "Soldat 1",
    "Soldat 2"
};
const char* niveaux_noms[NB_NIVEAUX] = {
    "Initiation",
    "Intermédiaire",
    "Difficile"
};
const char* map_noms[NB_LABYRINTHES] = {
    "Cave du Minotaure",
    "Volcan en fusion",
    "Montagne de glace"
};

char* sprites_paths[NB_PERSOS] = {
        "./assets/Soldier1.png",
        "./assets/Soldier2.png"
    };

char* labyrinth_paths[NB_LABYRINTHES] = {
        "./assets/Tileset.png",
        "./assets/Tileset_Volcan.png",
        "./assets/Tileset_Blue.png"
    };