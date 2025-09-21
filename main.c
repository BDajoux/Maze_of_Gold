#include "menu.h"
#include "globals.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <math.h>
#include "Recherches.h"
#include "partie_SDL.h"



int main(void) {
    time_t t = time(NULL);
    fprintf(stdout, "Initialisation du générateur de nombres aléatoires avec la graine : %ld\n", t);
    srand((unsigned int)t);
    init_lab_dimensions(WINDOW_MENU_WIDTH,WINDOW_MENU_HEIGHT, 30, 15); 
    if (exec_menu()) {
        exec_jeu();
    }
    return 0;
}