#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h> // pour exp et cos
#include "Labyrinth.h"
#include "Recherches.h"
#include "menu.h"
#include "globals.h"
#include "partie_SDL.h"

float soldier_speed = 1.0f;
float minotaur_speed = 2.f;
Methode methode = 1;

void afficher_ecran_chargement(SDL_Renderer* renderer, SDL_Texture* logo) {
    TTF_Init();
    TTF_Font* font = TTF_OpenFont("./assets/Polices/rubik/Rubik-Bold.ttf", 32);
    if (!font) font = TTF_OpenFont("/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf", 32);

    int logo_w, logo_h;
    SDL_QueryTexture(logo, NULL, NULL, &logo_w, &logo_h);
    float scale = 1.0f;
    int window_w = WINDOW_WIDTH, window_h = WINDOW_HEIGHT;
    float scale_x = (float)window_w / (float)logo_w / 2.0f;
    float scale_y = (float)window_h / (float)logo_h / 2.0f;
    scale = scale_x < scale_y ? scale_x : scale_y;
    int offset_x = (window_w - logo_w * scale) / 2;
    int offset_y = (window_h - logo_h * scale) / 2;

    const char* anims[] = {".", "..", "...", ".", "..", "..."};
    int anim_count = 6;
    int frame = 0;
    Uint32 start = SDL_GetTicks();
    SDL_Event e;
    int running = 1;

    while (SDL_GetTicks() - start < 3500 && running) { // 3.5 secondes
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = 0;
        }
        SDL_SetRenderDrawColor(renderer, 20, 20, 20, 255);
        SDL_RenderClear(renderer);

        // Affiche le logo centré
        afficher_texture_adaptee(renderer, logo, offset_y, offset_x, scale);

        // Texte "Chargement"
        SDL_Color color = {255, 255, 255, 255};
        SDL_Surface* surf = TTF_RenderUTF8_Blended(font, "Chargement", color);
        SDL_Texture* txt = SDL_CreateTextureFromSurface(renderer, surf);
        int tw = surf->w, th = surf->h;
        int base_x = window_w - tw - 100;
        SDL_Rect rect = {base_x, window_h - th - 60, tw, th};
        SDL_RenderCopy(renderer, txt, NULL, &rect);
        SDL_FreeSurface(surf);
        SDL_DestroyTexture(txt);

        // Animation . .. ...
        surf = TTF_RenderUTF8_Blended(font, anims[frame], color);
        txt = SDL_CreateTextureFromSurface(renderer, surf);
        int aw = surf->w, ah = surf->h;
        SDL_Rect arect = {base_x + tw + 10, window_h - ah - 60, aw, ah};
        SDL_RenderCopy(renderer, txt, NULL, &arect);
        SDL_FreeSurface(surf);
        SDL_DestroyTexture(txt);

        SDL_RenderPresent(renderer);

        SDL_Delay(250);
        frame = (frame + 1) % anim_count;
    }
    TTF_CloseFont(font);
}


void tracer_mur(SDL_Renderer* renderer, int i, int j, int nord, int est, int sud, int ouest, int tile_largeur, int tile_hauteur) {
    int x = j * tile_largeur;
    int y = i * tile_hauteur;

    if (nord) {
        SDL_RenderDrawLine(renderer, x, y, x + tile_largeur, y);
    }
    if (est) {
        SDL_RenderDrawLine(renderer, x + tile_largeur, y, x + tile_largeur, y + tile_hauteur);
    }
    if (sud) {
        SDL_RenderDrawLine(renderer, x, y + tile_hauteur, x + tile_largeur , y + tile_hauteur);
    }
    if (ouest) {
        SDL_RenderDrawLine(renderer, x, y, x, y + tile_hauteur);
    }
}

void tracer_case_transparente(SDL_Renderer* renderer, int i, int j, int tile_largeur, int tile_hauteur, Uint8 opacity) {
    int x = j * tile_largeur;
    int y = i * tile_hauteur;
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, opacity); // Rouge avec alpha
    SDL_Rect rect = {x, y, tile_largeur, tile_hauteur};
    SDL_RenderFillRect(renderer, &rect);
}


void affichage_traits(SDL_Renderer* renderer, int* score){
    int tile_largeur = WINDOW_WIDTH / WIDTH_LAB;
    int tile_hauteur = WINDOW_HEIGHT / HEIGHT_LAB;
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);

    for(int i = 0; i<HEIGHT_LAB; i++){
        for(int j = 0; j<WIDTH_LAB; j++){
            int k = score[i * WIDTH_LAB + j];
            int nord = (k&2) != 0;
            int est = (k&4) != 0;
            int sud = (k&8) != 0;
            int ouest = (k&1) != 0;
            tracer_mur(renderer, i, j, nord, est, sud, ouest, tile_largeur, tile_hauteur);
        }
    }
}

SDL_Rect* generate_spritesheet(SDL_Texture* texture, int cols, int rows) {
    if (!texture || cols <= 0 || rows <= 0) return NULL;

    int tex_w, tex_h;
    SDL_QueryTexture(texture, NULL, NULL, &tex_w, &tex_h);

    int sprite_w = tex_w / cols;
    int sprite_h = tex_h / rows;

    int nb_sprites = cols * rows;
    SDL_Rect* images = malloc(sizeof(SDL_Rect) * nb_sprites);

    int index = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            images[index].x = col * sprite_w;
            images[index].y = row * sprite_h;
            images[index].w = sprite_w;
            images[index].h = sprite_h;
            ++index;
        }
    }
    return images;
}

void bons_sprite(SDL_Texture* texture, SDL_Rect bonnes_textures[16], int cols, int rows, int colbase){
    SDL_Rect* rectangles = generate_spritesheet(texture, cols, rows); 
    bonnes_textures[0] = rectangles[((colbase + 0) * cols + 0)];
    bonnes_textures[1] = rectangles[((colbase + 0) * cols + 1)];
    bonnes_textures[2] = rectangles[((colbase + 0) * cols + 2)];
    bonnes_textures[3] = rectangles[((colbase + 0) * cols + 3)];
    bonnes_textures[4] = rectangles[((colbase + 1) * cols + 0)];
    bonnes_textures[5] = rectangles[((colbase + 1) * cols + 1)];
    bonnes_textures[6] = rectangles[((colbase + 1) * cols + 2)];
    bonnes_textures[7] = rectangles[((colbase + 1) * cols + 3)];
    bonnes_textures[8] = rectangles[((colbase + 2) * cols + 0)];
    bonnes_textures[9] = rectangles[((colbase + 2) * cols + 1)];
    bonnes_textures[10] = rectangles[((colbase + 2) * cols + 2)];
    bonnes_textures[11] = rectangles[((colbase + 2) * cols + 3)];
    bonnes_textures[12] = rectangles[((colbase + 3) * cols + 0)];
    bonnes_textures[13] = rectangles[((colbase + 3) * cols + 1)];
    bonnes_textures[14] = rectangles[((colbase + 3) * cols + 2)];
    bonnes_textures[15] = rectangles[((colbase + 3) * cols + 3)];
    free(rectangles);
}

void bons_rectangles(SDL_Texture* texture, SDL_Rect * bonnes_textures, int cols, int rows){
    SDL_Rect* rectangles = generate_spritesheet(texture, cols, rows); 
    bonnes_textures[0] = rectangles[(3 * cols + 3)];
    bonnes_textures[1] = rectangles[(2 * cols + 1)];
    bonnes_textures[2] = rectangles[(1 * cols + 7)];
    bonnes_textures[3] = rectangles[(0 * cols + 0)];
    bonnes_textures[4] = rectangles[(1 * cols + 6)];
    bonnes_textures[5] = rectangles[(2 * cols + 0)];
    bonnes_textures[6] = rectangles[(0 * cols + 1)];
    bonnes_textures[7] = rectangles[(2 * cols + 5)];
    bonnes_textures[8] = rectangles[(0 * cols + 6)];
    bonnes_textures[9] = rectangles[(1 * cols + 0)];
    bonnes_textures[10] = rectangles[(0 * cols + 7)];
    bonnes_textures[11] = rectangles[(2 * cols + 3)];
    bonnes_textures[12] = rectangles[(1 * cols + 1)];
    bonnes_textures[13] = rectangles[(2 * cols + 4)];
    bonnes_textures[14] = rectangles[(2 * cols + 2)];
    bonnes_textures[15] = rectangles[(3 * cols + 6)];
    bonnes_textures[16] = rectangles[(3 * cols + 0)];
    bonnes_textures[17] = rectangles[(3 * cols + 7)];
    bonnes_textures[18] = rectangles[(4 * cols + 1)];
    bonnes_textures[19] = rectangles[(5 * cols + 2)];
    bonnes_textures[20] = rectangles[(4 * cols + 5)];
    bonnes_textures[21] = rectangles[(4 * cols + 6)];
    bonnes_textures[22] = rectangles[(3 * cols + 1)];
    bonnes_textures[23] = rectangles[(4 * cols + 0)];
    bonnes_textures[24] = rectangles[(4 * cols + 2)];
    bonnes_textures[25] = rectangles[(5 * cols + 1)];
    bonnes_textures[26] = rectangles[(4 * cols + 7)];
    bonnes_textures[27] = rectangles[(5 * cols + 0)];
    bonnes_textures[28] = rectangles[(0 * cols + 2)];
    bonnes_textures[29] = rectangles[(0 * cols + 3)];
    bonnes_textures[30] = rectangles[(1 * cols + 2)];
    bonnes_textures[31] = rectangles[(1 * cols + 3)];
    bonnes_textures[32] = rectangles[(0 * cols + 4)];
    bonnes_textures[33] = rectangles[(0 * cols + 5)];
    bonnes_textures[34] = rectangles[(1 * cols + 4)];
    bonnes_textures[35] = rectangles[(1 * cols + 5)];
    bonnes_textures[36] = rectangles[(2 * cols + 6)];
    bonnes_textures[37] = rectangles[(2 * cols + 7)];
    bonnes_textures[38] = rectangles[(3 * cols + 4)];
    bonnes_textures[39] = rectangles[(3 * cols + 5)];
    bonnes_textures[40] = rectangles[(4 * cols + 3)];
    bonnes_textures[41] = rectangles[(4 * cols + 4)];
    bonnes_textures[42] = rectangles[(5 * cols + 3)];
    bonnes_textures[43] = rectangles[(5 * cols + 4)];
    bonnes_textures[44] = rectangles[(5 * cols + 5)];
    bonnes_textures[45] = rectangles[(5 * cols + 6)];
    bonnes_textures[46] = rectangles[(3 * cols + 2)];
    free(rectangles);
}

SDL_Rect affichage_bon_tile(SDL_Rect *textures, int * score, int i, int j){
    int curr = i * WIDTH_LAB + j;
    if(score[curr] == 12){
        int looked = curr-1-WIDTH_LAB;
        if(!(score[looked] & 8) && !(score[looked] & 4)){
            return textures[31];
        }
    }else if(score[curr] == 9){
        int looked = curr+1-WIDTH_LAB;
        if(looked >= 0 && curr%WIDTH_LAB < WIDTH_LAB-1){
            if(!(score[looked] & 8) && !(score[looked] & 1)){
                return textures[30];
            }
        }
    }else if(score[curr] == 8){
        int looked1 = curr-1-WIDTH_LAB;
        int looked2 = curr+1-WIDTH_LAB;
        if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 8) && !(score[looked2] & 1)){
            return textures[25];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && ((score[looked2] & 8) || (score[looked2] & 1))){
            return textures[26];
        }else if(!(score[looked2] & 8) && !(score[looked2] & 1) && ((score[looked1] & 8) || (score[looked1] & 4))){
            return textures[27];
        }

    }else if(score[curr] == 6){
        int looked = curr-1+WIDTH_LAB;
        if(!(score[looked] & 2) && !(score[looked] & 4)){
            return textures[29];
        }
    }else if(score[curr] == 4){
        int looked1 = curr-1-WIDTH_LAB;
        int looked2 = curr-1+WIDTH_LAB;
        if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 4) && !(score[looked2] & 2)){
            return textures[22];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && ((score[looked2] & 4) || (score[looked2] & 2))){
            return textures[24];
        }else if(!(score[looked2] & 4) && !(score[looked2] & 2) && ((score[looked1] & 8) || (score[looked1] & 4))){
            return textures[23];
        }
    }else if(score[curr] == 3){
        int looked = curr+1+WIDTH_LAB;
        if(!(score[looked] & 2) && !(score[looked] & 1)){
            return textures[28];
        }
    }else if(score[curr] == 2){
        int looked1 = curr-1+WIDTH_LAB;
        int looked2 = curr+1+WIDTH_LAB;
        if(!(score[looked1] & 2) && !(score[looked1] & 4) && !(score[looked2] & 1) && !(score[looked2] & 2)){
            return textures[19];
        }else if(!(score[looked1] & 2) && !(score[looked1] & 4) && ((score[looked2] & 1) || (score[looked2] & 2))){
            return textures[21];
        }else if(!(score[looked2] & 1) && !(score[looked2] & 2) && ((score[looked1] & 2) || (score[looked1] & 4))){
            return textures[20];
        }
    }else if(score[curr] == 1){
        int looked1 = curr+1-WIDTH_LAB;
        int looked2 = curr+1+WIDTH_LAB;
        if(!(score[looked1] & 1) && !(score[looked1] & 8) && !(score[looked2] & 1) && !(score[looked2] & 2)){
            return textures[16];
        }else if(!(score[looked1] & 1) && !(score[looked1] & 8) && ((score[looked2] & 1) || (score[looked2] & 2))){
            return textures[18];
        }else if(!(score[looked2] & 1) && !(score[looked2] & 2) && ((score[looked1] & 1) || (score[looked1] & 8))){
            return textures[17];
        }
    }else if(score[curr] == 0){
        int looked1 = curr-1-WIDTH_LAB;
        int looked2 = curr+1-WIDTH_LAB;
        int looked3 = curr-1+WIDTH_LAB;
        int looked4 = curr+1+WIDTH_LAB;
        if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && !(score[looked3] & 2) && !(score[looked3] & 4) && !(score[looked4] & 1) && !(score[looked4] & 2)){
            return textures[46];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && !(score[looked3] & 2) && !(score[looked3] & 4) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[32];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && !(score[looked4] & 1) && !(score[looked4] & 2) && ((score[looked3] & 2) || (score[looked3] & 4))){
            return textures[33];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked3] & 2) && !(score[looked3] & 4)
            && !(score[looked4] & 1) && !(score[looked4] & 2) && ((score[looked2] & 1) || (score[looked2] & 8))){
            return textures[34];
        }else if(!(score[looked2] & 1) && !(score[looked2] & 8) && !(score[looked3] & 2) && !(score[looked3] & 4)
            && !(score[looked4] & 1) && !(score[looked4] & 2) && ((score[looked1] & 8) || (score[looked1] & 4))){
            return textures[35];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && ((score[looked3] & 2) || (score[looked3] & 4)) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[36];
        }else if(!(score[looked3] & 2) && !(score[looked3] & 4) && !(score[looked4] & 1) && !(score[looked4] & 2)
            && ((score[looked1] & 8) || (score[looked1] & 4)) && ((score[looked2] & 1) || (score[looked2] & 8))){
            return textures[37];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && !(score[looked4] & 1) && !(score[looked4] & 2)
            && ((score[looked2] & 1) || (score[looked2] & 8)) && ((score[looked3] & 2) || (score[looked3] & 4))){
            return textures[40];
        }else if(!(score[looked3] & 2) && !(score[looked3] & 4) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && ((score[looked4] & 1) || (score[looked4] & 2)) && ((score[looked1] & 8) || (score[looked1] & 4))){
            return textures[41];
        }else if(!(score[looked3] & 2) && !(score[looked3] & 4) && !(score[looked1] & 8) && !(score[looked1] & 4)
            && ((score[looked2] & 1) || (score[looked2] & 8)) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[38];
        }else if(!(score[looked4] & 1) && !(score[looked4] & 2) && !(score[looked2] & 1) && !(score[looked2] & 8)
            && ((score[looked1] & 8) || (score[looked1] & 4)) && ((score[looked3] & 2) || (score[looked3] & 4))){
            return textures[39];
        }else if(!(score[looked1] & 8) && !(score[looked1] & 4) && ((score[looked3] & 2) || (score[looked3] & 4))
            && ((score[looked2] & 1) || (score[looked2] & 8)) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[42];
        }else if(!(score[looked2] & 1) && !(score[looked2] & 8) && ((score[looked1] & 8) || (score[looked1] & 4))
            && ((score[looked3] & 2) || (score[looked3] & 4)) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[43];
        }else if(!(score[looked3] & 2) && !(score[looked3] & 4) && ((score[looked1] & 8) || (score[looked1] & 4))
            && ((score[looked2] & 1) || (score[looked2] & 8)) && ((score[looked4] & 1) || (score[looked4] & 2))){
            return textures[44];
        }else if(!(score[looked4] & 1) && !(score[looked4] & 2) && ((score[looked2] & 1) || (score[looked2] & 8))
            && ((score[looked1] & 8) || (score[looked1] & 4)) && ((score[looked3] & 2) || (score[looked3] & 4))){
            return textures[45];
        }
    }

    return textures[score[curr]];
}

void affichage_tiles(SDL_Renderer* renderer, SDL_Texture* texture, SDL_Rect bonnes_textures[47], int* score) {
    int tile_largeur = WINDOW_WIDTH / WIDTH_LAB;
    int tile_hauteur = WINDOW_HEIGHT / HEIGHT_LAB;

    for (int i = 0; i < HEIGHT_LAB; i++) {
        for (int j = 0; j < WIDTH_LAB; j++) {
            SDL_Rect src = affichage_bon_tile(bonnes_textures,score,i,j);
            SDL_Rect dest = {
                .x = j * tile_largeur,
                .y = i * tile_hauteur,
                .w = tile_largeur,
                .h = tile_hauteur
            };
            SDL_RenderCopy(renderer, texture, &src, &dest);
        }
    }
}

void affichage_carres_transparents(SDL_Renderer* renderer, S* resultat, int window_width, int window_height) {
    int tile_largeur = window_width / WIDTH_LAB;
    int tile_hauteur = window_height / HEIGHT_LAB;

    // Trouver la distance max pour normaliser
    int dmax = 1;
    for (int i = 0; i < resultat->taille; i++)
        if (resultat->visites[i] && resultat->distance[i] > dmax)
            dmax = resultat->distance[i];

    for (int i = 0; i < resultat->taille; i++) {
        if (resultat->visites[i]) {
            int x = (i % WIDTH_LAB);
            int y = (i / WIDTH_LAB);
            // Opacité max (proche) = 200, min (loin) = 30
            Uint8 opacity = 240 - (Uint8)(170.0 * resultat->distance[i] / dmax);
            tracer_case_transparente(renderer, y, x, tile_largeur, tile_hauteur, opacity);
        }
    }
}

void affichage_plus_court_chemin(SDL_Renderer* renderer, int* chemin, int taille_chemin, int window_width, int window_height, SDL_Color couleur, int decalage_couleur) {
    int tile_largeur = window_width / WIDTH_LAB;
    int tile_hauteur = window_height / HEIGHT_LAB;

    SDL_SetRenderDrawColor(renderer, couleur.r, couleur.g, couleur.b, couleur.a);

    for (int i = 0; i < taille_chemin - 1; i++) {
        int x1 = (chemin[i] % WIDTH_LAB) * tile_largeur + tile_largeur / 2;
        int y1 = (chemin[i] / WIDTH_LAB) * tile_hauteur + tile_hauteur / 2;
        int x2 = (chemin[i + 1] % WIDTH_LAB) * tile_largeur + tile_largeur / 2;
        int y2 = (chemin[i + 1] / WIDTH_LAB) * tile_hauteur + tile_hauteur / 2;

        SDL_RenderDrawLine(renderer, x1+decalage_couleur, y1+decalage_couleur, x2+decalage_couleur, y2+decalage_couleur);
    }
}


void end_sdl(char ok, const char* msg, SDL_Window* window, SDL_Renderer* renderer) {
    char msg_formated[255];
    int l;

    if (!ok) {
        strncpy(msg_formated, msg, 250);
        l = strlen(msg_formated);
        strcpy(msg_formated + l, " : %s\n");
        SDL_Log(msg_formated, SDL_GetError());
    }

    if (renderer != NULL) SDL_DestroyRenderer(renderer);
    if (window != NULL) SDL_DestroyWindow(window);

    SDL_Quit();
    if (!ok) exit(EXIT_FAILURE);
}

SDL_Texture* load_texture_from_image(char* file_image_name, SDL_Window* window, SDL_Renderer* renderer) {
    SDL_Surface* my_image = IMG_Load(file_image_name);
    if (my_image == NULL)
        end_sdl(0, "Chargement de l'image impossible", window, renderer);

    SDL_Texture* texture_sprite = SDL_CreateTextureFromSurface(renderer, my_image);
    SDL_FreeSurface(my_image);

    if (texture_sprite == NULL)
        end_sdl(0, "Échec de la transformation de la surface en texture", window, renderer);

    return texture_sprite;
}

void plus_court_chemin(S* resultat, int pos0x, int pos0y, int pos1x, int pos1y, int *chemin, int* score, int * nb_noeuds) {
    int start = pos0x + WIDTH_LAB * pos0y;
    int end = pos1x + WIDTH_LAB * pos1y;

    int i = 0;
    int courant = end;
    chemin[i++] = courant;

    while (courant != start) {
        int x = courant % WIDTH_LAB;
        int y = courant / WIDTH_LAB;
        int score_courant = score[courant];
        int min_dist = resultat->distance[courant];
        int next = -1;

        // Parcours des 4 voisins (droite, gauche, bas, haut)
        int voisins[4][2] = { {x+1, y}, {x-1, y}, {x, y+1}, {x, y-1} };
        int murs[4] = {4, 1, 8, 2}; // bits correspondants : droite, gauche, bas, haut

        for (int v = 0; v < 4; v++) {
            if ((score_courant & murs[v]) == 0) { // Si le mur est ouvert dans cette direction
                int nx = voisins[v][0], ny = voisins[v][1];
                if (nx >= 0 && nx < WIDTH_LAB && ny >= 0 && ny < HEIGHT_LAB) {
                    int voisin_idx = ny * WIDTH_LAB + nx;
                    if (resultat->visites[voisin_idx] && resultat->distance[voisin_idx] < min_dist) {
                        min_dist = resultat->distance[voisin_idx];
                        next = voisin_idx;
                    }
                }
            }
        }
        if (next == -1) {
            // Pas de chemin trouvé (devrait être impossible si BFS/Dijkstra correct)
            break;
        }
        courant = next;
        chemin[i++] = courant;
    }
    *nb_noeuds = i;
    // Le chemin est dans le sens arrivée -> départ, tu peux l'inverser si besoin
}

void plus_court_chemin_A_star(AStarState* state, int origine, int but, int *chemin, int * nb_noeuds) {
    if (state->parent[but] == -1) {
        printf("Aucun chemin trouvé de %d à %d\n", origine, but);
        return;
    }
    int index = 0;
    for (int v = but; v != -1; v = state->parent[v]) {
        chemin[index++] = v;
    }
    *nb_noeuds = index;
}

void inverser_chemin(int* chemin, int taille) {
    for (int i = 0; i < taille / 2; i++) {
        int tmp = chemin[i];
        chemin[i] = chemin[taille - 1 - i];
        chemin[taille - 1 - i] = tmp;
    }
}

void suivre_chemin(SDL_Rect * destination, SDL_bool * end, SDL_bool * inmovement, int nb_noeuds, int * j, int * chemin, int * indice_chemin, int * cible_x, int * cible_y) {
    if (*indice_chemin < nb_noeuds) {
    // Si le sprite est arrivé à la cible, passe à la suivante
        if (abs(destination->x - *cible_x) <= (WINDOW_WIDTH/WIDTH_LAB) / 6 && abs(destination->y - *cible_y) <= (WINDOW_HEIGHT/HEIGHT_LAB)/6) {
            (*indice_chemin)++;
            if (*indice_chemin < nb_noeuds) {
                int idx = chemin[*indice_chemin];
                int x = idx % WIDTH_LAB;
                int y = idx / WIDTH_LAB;
                *cible_x = x * (WINDOW_WIDTH / WIDTH_LAB);
                *cible_y = y * (WINDOW_HEIGHT / HEIGHT_LAB) - 4;
            }
        } else {
            // Animation : avance de 3 pixels vers la cible
            if (destination->x < *cible_x) {
                destination->x += minotaur_speed;
                if (destination->x > *cible_x) destination->x = *cible_x;
                *j = 2; // droite
            } else if (destination->x > *cible_x) {
                destination->x -= minotaur_speed;
                if (destination->x < *cible_x) destination->x = *cible_x;
                *j = 3; // gauche
            } else if (destination->y < *cible_y) {
                destination->y += minotaur_speed;
                if (destination->y > *cible_y) destination->y = *cible_y;
                *j = 0; // bas
            } else if (destination->y > *cible_y) {
                destination->y -= minotaur_speed;
                if (destination->y < *cible_y) destination->y = *cible_y;
                *j = 1; // haut
            }
            *inmovement = SDL_TRUE;
        }
    }
    if(*indice_chemin == nb_noeuds){
        *end = SDL_TRUE; // Le sprite est à la fin du chemin
    }

}
void deplacement_et_collisions(SDL_Rect* destination_soldier, SDL_bool * inmovement2, float soldier_current_speed, int* k, int * score, const Uint8 * keystate){
    
    int wall_margin_left = CELL_SIZE / 2.7;
    int wall_margin_right = CELL_SIZE / 2.7;
    int wall_margin_top = CELL_SIZE / 2.5;
    int wall_margin_bottom = CELL_SIZE / 2;
    int corner_margin = CELL_SIZE / 4; // Marge supplémentaire pour les coins

    int cell_width = WINDOW_WIDTH / WIDTH_LAB;
    int cell_height = WINDOW_HEIGHT / HEIGHT_LAB;

    int current_x = destination_soldier->x + destination_soldier->w/2;
    int current_y = destination_soldier->y + destination_soldier->h/2;

    *inmovement2 = SDL_FALSE;

    // Bas
    if (keystate[SDL_SCANCODE_DOWN]) {
        int new_y = current_y + soldier_current_speed;
        
        int current_cell_x = current_x / cell_width;
        int current_cell_y = current_y / cell_height;
        int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
        SDL_bool can_move = SDL_TRUE;
        
        // Vérifier le mur bas de la case actuelle
        if (current_score & 8) {
            int wall_position = (current_cell_y + 1) * cell_height;
            if (new_y > wall_position - wall_margin_bottom) {
                can_move = SDL_FALSE;
            }
        }
        
        // Vérifier les coins : si on est près des bords gauche/droit de la case
        int pos_in_cell_x = current_x % cell_width;
        
        // Coin bas-gauche : vérifier TOUS les murs qui peuvent bloquer
        if (pos_in_cell_x < corner_margin && current_cell_x > 0) {
            // Mur bas de la case de gauche
            int left_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x - 1)];
            if (left_cell_score & 8) {
                int wall_position = (current_cell_y + 1) * cell_height;
                if (new_y > wall_position - wall_margin_bottom) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Vérifier le mur droit de la case de gauche (jonction verticale)
            if (left_cell_score & 4) {
                int wall_position = current_cell_x * cell_width;
                if (current_x < wall_position + wall_margin_left) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Si on va dans la case du bas-gauche, vérifier ses murs
            if (current_cell_y < HEIGHT_LAB - 1) {
                int bottom_left_score = score[(current_cell_y + 1) * WIDTH_LAB + (current_cell_x - 1)];
                // Mur haut de la case bas-gauche
                if (bottom_left_score & 2) {
                    int wall_position = (current_cell_y + 1) * cell_height;
                    if (new_y > wall_position - wall_margin_bottom) {
                        can_move = SDL_FALSE;
                    }
                }
                // Mur droit de la case bas-gauche  
                if (bottom_left_score & 4) {
                    int wall_position = current_cell_x * cell_width;
                    if (current_x < wall_position + wall_margin_left) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        // Coin bas-droit : même logique
        if (pos_in_cell_x > cell_width - corner_margin && current_cell_x < WIDTH_LAB - 1) {
            // Mur bas de la case de droite
            int right_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x + 1)];
            if (right_cell_score & 8) {
                int wall_position = (current_cell_y + 1) * cell_height;
                if (new_y > wall_position - wall_margin_bottom) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur gauche de la case de droite (jonction verticale)
            if (right_cell_score & 1) {
                int wall_position = (current_cell_x + 1) * cell_width;
                if (current_x > wall_position - wall_margin_right) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case bas-droite
            if (current_cell_y < HEIGHT_LAB - 1) {
                int bottom_right_score = score[(current_cell_y + 1) * WIDTH_LAB + (current_cell_x + 1)];
                if (bottom_right_score & 2) { // Mur haut
                    int wall_position = (current_cell_y + 1) * cell_height;
                    if (new_y > wall_position - wall_margin_bottom) {
                        can_move = SDL_FALSE;
                    }
                }
                if (bottom_right_score & 1) { // Mur gauche
                    int wall_position = (current_cell_x + 1) * cell_width;
                    if (current_x > wall_position - wall_margin_right) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        if (can_move && new_y < WINDOW_HEIGHT) {
            destination_soldier->y += soldier_current_speed;
            *inmovement2 = SDL_TRUE;
            *k = 0;
        }
    }
    // Haut
    else if (keystate[SDL_SCANCODE_UP]) {
        int new_y = current_y - soldier_current_speed;
        
        int current_cell_x = current_x / cell_width;
        int current_cell_y = current_y / cell_height;
        int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
        SDL_bool can_move = SDL_TRUE;
        
        // Vérifier le mur haut de la case actuelle
        if (current_score & 2) {
            int wall_position = current_cell_y * cell_height;
            if (new_y < wall_position + wall_margin_top) {
                can_move = SDL_FALSE;
            }
        }
        
        int pos_in_cell_x = current_x % cell_width;
        
        // Coin haut-gauche
        if (pos_in_cell_x < corner_margin && current_cell_x > 0) {
            int left_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x - 1)];
            if (left_cell_score & 2) { // Mur haut de la case de gauche
                int wall_position = current_cell_y * cell_height;
                if (new_y < wall_position + wall_margin_top) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur droit de la case de gauche
            if (left_cell_score & 4) {
                int wall_position = current_cell_x * cell_width;
                if (current_x < wall_position + wall_margin_left) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case haut-gauche
            if (current_cell_y > 0) {
                int top_left_score = score[(current_cell_y - 1) * WIDTH_LAB + (current_cell_x - 1)];
                if (top_left_score & 8) { // Mur bas
                    int wall_position = current_cell_y * cell_height;
                    if (new_y < wall_position + wall_margin_top) {
                        can_move = SDL_FALSE;
                    }
                }
                if (top_left_score & 4) { // Mur droit
                    int wall_position = current_cell_x * cell_width;
                    if (current_x < wall_position + wall_margin_left) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        // Coin haut-droit
        if (pos_in_cell_x > cell_width - corner_margin && current_cell_x < WIDTH_LAB - 1) {
            int right_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x + 1)];
            if (right_cell_score & 2) { // Mur haut de la case de droite
                int wall_position = current_cell_y * cell_height;
                if (new_y < wall_position + wall_margin_top) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur gauche de la case de droite
            if (right_cell_score & 1) {
                int wall_position = (current_cell_x + 1) * cell_width;
                if (current_x > wall_position - wall_margin_right) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case haut-droite
            if (current_cell_y > 0) {
                int top_right_score = score[(current_cell_y - 1) * WIDTH_LAB + (current_cell_x + 1)];
                if (top_right_score & 8) { // Mur bas
                    int wall_position = current_cell_y * cell_height;
                    if (new_y < wall_position + wall_margin_top) {
                        can_move = SDL_FALSE;
                    }
                }
                if (top_right_score & 1) { // Mur gauche
                    int wall_position = (current_cell_x + 1) * cell_width;
                    if (current_x > wall_position - wall_margin_right) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        if (can_move && new_y >= 0) {
            destination_soldier->y -= soldier_current_speed;
            *inmovement2 = SDL_TRUE;
            *k = 1;
        }
    }
    // Droite
    else if (keystate[SDL_SCANCODE_RIGHT]) {
        int new_x = current_x + soldier_current_speed;
        
        int current_cell_x = current_x / cell_width;
        int current_cell_y = current_y / cell_height;
        int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
        SDL_bool can_move = SDL_TRUE;
        
        // Vérifier le mur droit de la case actuelle
        if (current_score & 4) {
            int wall_position = (current_cell_x + 1) * cell_width;
            if (new_x > wall_position - wall_margin_right) {
                can_move = SDL_FALSE;
            }
        }
        
        int pos_in_cell_y = current_y % cell_height;
        
        // Coin droit-haut
        if (pos_in_cell_y < corner_margin && current_cell_y > 0) {
            int top_cell_score = score[(current_cell_y - 1) * WIDTH_LAB + current_cell_x];
            if (top_cell_score & 4) { // Mur droit de la case du haut
                int wall_position = (current_cell_x + 1) * cell_width;
                if (new_x > wall_position - wall_margin_right) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur bas de la case du haut
            if (top_cell_score & 8) {
                int wall_position = current_cell_y * cell_height;
                if (current_y < wall_position + wall_margin_top) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case haut-droite
            if (current_cell_x < WIDTH_LAB - 1) {
                int top_right_score = score[(current_cell_y - 1) * WIDTH_LAB + (current_cell_x + 1)];
                if (top_right_score & 1) { // Mur gauche
                    int wall_position = (current_cell_x + 1) * cell_width;
                    if (new_x > wall_position - wall_margin_right) {
                        can_move = SDL_FALSE;
                    }
                }
                if (top_right_score & 8) { // Mur bas
                    int wall_position = current_cell_y * cell_height;
                    if (current_y < wall_position + wall_margin_top) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        // Coin droit-bas
        if (pos_in_cell_y > cell_height - corner_margin && current_cell_y < HEIGHT_LAB - 1) {
            int bottom_cell_score = score[(current_cell_y + 1) * WIDTH_LAB + current_cell_x];
            if (bottom_cell_score & 4) { // Mur droit de la case du bas
                int wall_position = (current_cell_x + 1) * cell_width;
                if (new_x > wall_position - wall_margin_right) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur haut de la case du bas
            if (bottom_cell_score & 2) {
                int wall_position = (current_cell_y + 1) * cell_height;
                if (current_y > wall_position - wall_margin_bottom) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case bas-droite
            if (current_cell_x < WIDTH_LAB - 1) {
                int bottom_right_score = score[(current_cell_y + 1) * WIDTH_LAB + (current_cell_x + 1)];
                if (bottom_right_score & 1) { // Mur gauche
                    int wall_position = (current_cell_x + 1) * cell_width;
                    if (new_x > wall_position - wall_margin_right) {
                        can_move = SDL_FALSE;
                    }
                }
                if (bottom_right_score & 2) { // Mur haut
                    int wall_position = (current_cell_y + 1) * cell_height;
                    if (current_y > wall_position - wall_margin_bottom) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        if (can_move && new_x < WINDOW_WIDTH) {
            destination_soldier->x += soldier_current_speed;
            *inmovement2 = SDL_TRUE;
            *k = 2;
        }
    }
    // Gauche
    else if (keystate[SDL_SCANCODE_LEFT]) {
        int new_x = current_x - soldier_current_speed;
        
        int current_cell_x = current_x / cell_width;
        int current_cell_y = current_y / cell_height;
        int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
        SDL_bool can_move = SDL_TRUE;
        
        // Vérifier le mur gauche de la case actuelle
        if (current_score & 1) {
            int wall_position = current_cell_x * cell_width;
            if (new_x < wall_position + wall_margin_left) {
                can_move = SDL_FALSE;
            }
        }
        
        int pos_in_cell_y = current_y % cell_height;
        
        // Coin gauche-haut
        if (pos_in_cell_y < corner_margin && current_cell_y > 0) {
            int top_cell_score = score[(current_cell_y - 1) * WIDTH_LAB + current_cell_x];
            if (top_cell_score & 1) { // Mur gauche de la case du haut
                int wall_position = current_cell_x * cell_width;
                if (new_x < wall_position + wall_margin_left) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur bas de la case du haut
            if (top_cell_score & 8) {
                int wall_position = current_cell_y * cell_height;
                if (current_y < wall_position + wall_margin_top) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case haut-gauche
            if (current_cell_x > 0) {
                int top_left_score = score[(current_cell_y - 1) * WIDTH_LAB + (current_cell_x - 1)];
                if (top_left_score & 4) { // Mur droit
                    int wall_position = current_cell_x * cell_width;
                    if (new_x < wall_position + wall_margin_left) {
                        can_move = SDL_FALSE;
                    }
                }
                if (top_left_score & 8) { // Mur bas
                    int wall_position = current_cell_y * cell_height;
                    if (current_y < wall_position + wall_margin_top) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        // Coin gauche-bas
        if (pos_in_cell_y > cell_height - corner_margin && current_cell_y < HEIGHT_LAB - 1) {
            int bottom_cell_score = score[(current_cell_y + 1) * WIDTH_LAB + current_cell_x];
            if (bottom_cell_score & 1) { // Mur gauche de la case du bas
                int wall_position = current_cell_x * cell_width;
                if (new_x < wall_position + wall_margin_left) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Mur haut de la case du bas
            if (bottom_cell_score & 2) {
                int wall_position = (current_cell_y + 1) * cell_height;
                if (current_y > wall_position - wall_margin_bottom) {
                    can_move = SDL_FALSE;
                }
            }
            
            // NOUVEAU : Case bas-gauche
            if (current_cell_x > 0) {
                int bottom_left_score = score[(current_cell_y + 1) * WIDTH_LAB + (current_cell_x - 1)];
                if (bottom_left_score & 4) { // Mur droit
                    int wall_position = current_cell_x * cell_width;
                    if (new_x < wall_position + wall_margin_left) {
                        can_move = SDL_FALSE;
                    }
                }
                if (bottom_left_score & 2) { // Mur haut
                    int wall_position = (current_cell_y + 1) * cell_height;
                    if (current_y > wall_position - wall_margin_bottom) {
                        can_move = SDL_FALSE;
                    }
                }
            }
        }
        
        if (can_move && new_x >= 0) {
            destination_soldier->x -= soldier_current_speed;
            *inmovement2 = SDL_TRUE;
            *k = 3;
        }
    }
}

// void deplacement_et_collisions(SDL_Rect* destination_soldier, SDL_bool * inmovement2, int* k, int * score, const Uint8 * keystate){
//     int wall_margin_left = WINDOW_WIDTH/WIDTH_LAB/4;
//     int wall_margin_right = WINDOW_WIDTH/WIDTH_LAB/4;
//     int wall_margin_top = WINDOW_HEIGHT/HEIGHT_LAB/8;
//     int wall_margin_bottom = WINDOW_HEIGHT/HEIGHT_LAB/2;
//     int corner_margin = CELL_SIZE/4; // Marge supplémentaire pour les coinsk

//     int cell_width = WINDOW_WIDTH / WIDTH_LAB;
//     int cell_height = WINDOW_HEIGHT / HEIGHT_LAB;

//     int current_x = destination_soldier->x + destination_soldier->w/2;
//     int current_y = destination_soldier->y + destination_soldier->h/2;

//     *inmovement2 = SDL_FALSE;

//     // Bas
//     if (keystate[SDL_SCANCODE_DOWN]) {
//         int new_y = current_y + soldier_speed;
        
//         int current_cell_x = current_x / cell_width;
//         int current_cell_y = current_y / cell_height;
//         int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
//         SDL_bool can_move = SDL_TRUE;
        
//         // Vérifier le mur bas de la case actuelle
//         if (current_score & 8) {
//             int wall_position = (current_cell_y + 1) * cell_height;
//             if (new_y > wall_position - wall_margin_bottom) {
//                 can_move = SDL_FALSE;
//             }
//         }
        
//         // Vérifier les coins : si on est près des bords gauche/droit de la case
//         int pos_in_cell_x = current_x % cell_width;
        
//         // Coin bas-gauche : vérifier TOUS les murs qui peuvent bloquer
//         if (pos_in_cell_x < corner_margin && current_cell_x > 0) {
//             // Mur bas de la case de gauche
//             int left_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x - 1)];
//             if (left_cell_score & 8) {
//                 int wall_position = (current_cell_y + 1) * cell_height;
//                 if (new_y > wall_position - wall_margin_bottom) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         // Coin bas-droit : même logique
//         if (pos_in_cell_x > cell_width - corner_margin && current_cell_x < WIDTH_LAB - 1) {
//             // Mur bas de la case de droite
//             int right_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x + 1)];
//             if (right_cell_score & 8) {
//                 int wall_position = (current_cell_y + 1) * cell_height;
//                 if (new_y > wall_position - wall_margin_bottom) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         if (can_move && new_y < WINDOW_HEIGHT) {
//             destination_soldier->y += soldier_speed;
//             *inmovement2 = SDL_TRUE;
//             *k = 0;
//         }
//     }
//     // Haut
//     else if (keystate[SDL_SCANCODE_UP]) {
//         int new_y = current_y - soldier_speed;
        
//         int current_cell_x = current_x / cell_width;
//         int current_cell_y = current_y / cell_height;
//         int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
//         SDL_bool can_move = SDL_TRUE;
        
//         // Vérifier le mur haut de la case actuelle
//         if (current_score & 2) {
//             int wall_position = current_cell_y * cell_height;
//             if (new_y < wall_position + wall_margin_top) {
//                 can_move = SDL_FALSE;
//             }
//         }
        
//         int pos_in_cell_x = current_x % cell_width;
        
//         // Coin haut-gauche
//         if (pos_in_cell_x < corner_margin && current_cell_x > 0) {
//             int left_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x - 1)];
//             if (left_cell_score & 2) { // Mur haut de la case de gauche
//                 int wall_position = current_cell_y * cell_height;
//                 if (new_y < wall_position + wall_margin_top) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         // Coin haut-droit
//         if (pos_in_cell_x > cell_width - corner_margin && current_cell_x < WIDTH_LAB - 1) {
//             int right_cell_score = score[current_cell_y * WIDTH_LAB + (current_cell_x + 1)];
//             if (right_cell_score & 2) { // Mur haut de la case de droite
//                 int wall_position = current_cell_y * cell_height;
//                 if (new_y < wall_position + wall_margin_top) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         if (can_move && new_y >= 0) {
//             destination_soldier->y -= soldier_speed;
//             *inmovement2 = SDL_TRUE;
//             *k = 1;
//         }
//     }
//     // Droite
//     else if (keystate[SDL_SCANCODE_RIGHT]) {
//         int new_x = current_x + soldier_speed;
        
//         int current_cell_x = current_x / cell_width;
//         int current_cell_y = current_y / cell_height;
//         int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
//         SDL_bool can_move = SDL_TRUE;
        
//         // Vérifier le mur droit de la case actuelle
//         if (current_score & 4) {
//             int wall_position = (current_cell_x + 1) * cell_width;
//             if (new_x > wall_position - wall_margin_right) {
//                 can_move = SDL_FALSE;
//             }
//         }
        
//         int pos_in_cell_y = current_y % cell_height;
        
//         // Coin droit-haut
//         if (pos_in_cell_y < corner_margin && current_cell_y > 0) {
//             int top_cell_score = score[(current_cell_y - 1) * WIDTH_LAB + current_cell_x];
//             if (top_cell_score & 4) { // Mur droit de la case du haut
//                 int wall_position = (current_cell_x + 1) * cell_width;
//                 if (new_x > wall_position - wall_margin_right) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         // Coin droit-bas
//         if (pos_in_cell_y > cell_height - corner_margin && current_cell_y < HEIGHT_LAB - 1) {
//             int bottom_cell_score = score[(current_cell_y + 1) * WIDTH_LAB + current_cell_x];
//             if (bottom_cell_score & 4) { // Mur droit de la case du bas
//                 int wall_position = (current_cell_x + 1) * cell_width;
//                 if (new_x > wall_position - wall_margin_right) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         if (can_move && new_x < WINDOW_WIDTH) {
//             destination_soldier->x += soldier_speed;
//             *inmovement2 = SDL_TRUE;
//             *k = 2;
//         }
//     }
//     // Gauche
//     else if (keystate[SDL_SCANCODE_LEFT]) {
//         int new_x = current_x - soldier_speed;
        
//         int current_cell_x = current_x / cell_width;
//         int current_cell_y = current_y / cell_height;
//         int current_score = score[current_cell_y * WIDTH_LAB + current_cell_x];
        
//         SDL_bool can_move = SDL_TRUE;
        
//         // Vérifier le mur gauche de la case actuelle
//         if (current_score & 1) {
//             int wall_position = current_cell_x * cell_width;
//             if (new_x < wall_position + wall_margin_left) {
//                 can_move = SDL_FALSE;
//             }
//         }
        
//         int pos_in_cell_y = current_y % cell_height;
        
//         // Coin gauche-haut
//         if (pos_in_cell_y < corner_margin && current_cell_y > 0) {
//             int top_cell_score = score[(current_cell_y - 1) * WIDTH_LAB + current_cell_x];
//             if (top_cell_score & 1) { // Mur gauche de la case du haut
//                 int wall_position = current_cell_x * cell_width;
//                 if (new_x < wall_position + wall_margin_left) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         // Coin gauche-bas
//         if (pos_in_cell_y > cell_height - corner_margin && current_cell_y < HEIGHT_LAB - 1) {
//             int bottom_cell_score = score[(current_cell_y + 1) * WIDTH_LAB + current_cell_x];
//             if (bottom_cell_score & 1) { // Mur gauche de la case du bas
//                 int wall_position = current_cell_x * cell_width;
//                 if (new_x < wall_position + wall_margin_left) {
//                     can_move = SDL_FALSE;
//                 }
//             }
            
//         }
        
//         if (can_move && new_x >= 0) {
//             destination_soldier->x -= soldier_speed;
//             *inmovement2 = SDL_TRUE;
//             *k = 3;
//         }
//     }
// }




void afficher_vision_line_of_sight_cercle(SDL_Renderer* renderer, SDL_Rect* destination, int rayon_vision) {
    int joueur_x = destination->x + destination->w / 2;
    int joueur_y = destination->y + destination->h / 2;

    const int block_size = 10; // bloc style Minecraft

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255); // couleur noire opaque

    for (int y = 0; y < WINDOW_HEIGHT; y += block_size) {
        for (int x = 0; x < WINDOW_WIDTH; x += block_size) {
            int dx = x + block_size / 2 - joueur_x;
            int dy = y + block_size / 2 - joueur_y;
            float distance = sqrtf(dx * dx + dy * dy);

            if (distance > rayon_vision) {
                SDL_Rect rect = { x, y, block_size, block_size };
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}

void get_case_from_position(SDL_Rect* rect, int offset_x, int offset_y, int* col, int* lig) {
    *col = (rect->x + rect->w / 2) / offset_x;
    *lig = (rect->y + rect->h / 2) / offset_y;
    if (*col < 0) *col = 0;
    if (*col >= WIDTH_LAB) *col = WIDTH_LAB - 1;
    if (*lig < 0) *lig = 0;
    if (*lig >= HEIGHT_LAB) *lig = HEIGHT_LAB - 1;
}

void afficher_texture_adaptee(SDL_Renderer* renderer, SDL_Texture* texture, int offset_y, int offset_x, float scale) {
    int tex_w, tex_h;
    SDL_QueryTexture(texture, NULL, NULL, &tex_w, &tex_h);

    int dest_w = tex_w * scale;
    int dest_h = tex_h * scale;
    int dest_x = offset_x;
    int dest_y = offset_y;

    SDL_Rect dest = {dest_x, dest_y, dest_w, dest_h};
    SDL_RenderCopy(renderer, texture, NULL, &dest);
}

IG_Button creer_bouton(char* image, const char* nom, int x, int y, int w, int h, SDL_Renderer* renderer, SDL_Window* window) {
    SDL_Texture* bouton = load_texture_from_image(image, window, renderer);

    IG_Button btn = {
    .rect = {x, y, w, h},
    .rect_active = {x, y, w, h},
    .texture = bouton,
    .dessus = SDL_FALSE,
    .visible = SDL_TRUE
    };
    strncpy(btn.nom, nom, sizeof(btn.nom) - 1);
    btn.nom[sizeof(btn.nom) - 1] = '\0';

    return btn;
}

void afficher_tresor_bouton_porte(SDL_Renderer* renderer, SDL_Texture* texture, SDL_Rect* sprite_source, int x, int y, int case_w, int case_h) {
    // Dimensions naturelles du sprite
    int sprite_w = sprite_source->w;
    int sprite_h = sprite_source->h;

    // Facteur d’échelle pour qu’il tienne dans une case
    float scale_x = (float)case_w / sprite_w;
    float scale_y = (float)case_h / sprite_h;

    float scale = 0.4 * ((scale_x < scale_y) ? scale_x : scale_y); // Uniformiser l’échelle

    int dest_w = sprite_w * scale;
    int dest_h = sprite_h * scale;

    // Centrer dans la cellule
    int dest_x = x + (case_w - dest_w) / 2;
    int dest_y = y + (case_h - dest_h) / 1.5;

    SDL_Rect dest = { dest_x, dest_y, dest_w, dest_h };
    SDL_RenderCopy(renderer, texture, sprite_source, &dest);
}

void interactions_boutons(IG_Button* bouton, int count, SDL_Event* event,
                          SDL_Rect* destination_soldier, SDL_Rect* destination_minotaure,
                          int offset_x, int offset_y, SDL_Rect* bouton_active,
                          bool* bouton_active_flag, int porte_x, int porte_y, bool* running,bool *afficher_victoire) {
    int x_soldier, y_soldier;   
    get_case_from_position(destination_soldier, offset_x, offset_y, &x_soldier, &y_soldier);

    int x_minotaur, y_minotaur;
    get_case_from_position(destination_minotaure, offset_x, offset_y, &x_minotaur, &y_minotaur);

    for (int i = 0; i < count; i++) {
        IG_Button* b = &bouton[i];

        int bouton_case_x = b->rect.x / offset_x;
        int bouton_case_y = b->rect.y / offset_y;


        // Le soldier ou le minotaure est sur la même case que le bouton
        if (x_soldier == bouton_case_x && y_soldier == bouton_case_y) {

            if (event->type == SDL_KEYDOWN && event->key.keysym.sym == SDLK_e) {
                b->rect_active = *bouton_active;
                *bouton_active_flag = true;

                printf("Bouton activé !\n");
            }


        }
        if (x_minotaur == bouton_case_x && y_minotaur == bouton_case_y){
            b->rect_active = *bouton_active;
            
            *bouton_active_flag = true;
            printf("Bouton activé !\n");
        }

    }
    int porte_case_x = porte_x / offset_x;
    int porte_case_y = porte_y / offset_y;

    if (x_soldier == porte_case_x && y_soldier == porte_case_y) {
        SDL_ShowSimpleMessageBox(SDL_MESSAGEBOX_INFORMATION, "Fin du jeu", "Vous avez atteint la porte !", NULL);
        *afficher_victoire = true;
        *running = false;

    }
}





TTF_Font* init_police(const char* path, int taille) {
    if (TTF_Init() == -1) {
        fprintf(stderr, "Erreur TTF_Init : %s\n", TTF_GetError());
        exit(EXIT_FAILURE);
    }

    TTF_Font* font = TTF_OpenFont(path, taille);
    if (!font) {
        fprintf(stderr, "Erreur chargement police Rubik : %s\n", TTF_GetError());
        font = TTF_OpenFont(path, taille);
        if (!font) {
            fprintf(stderr, "Erreur chargement police DejaVu : %s\n", TTF_GetError());
            exit(EXIT_FAILURE);
        }
    }

    return font;
}


void afficher_message(SDL_Renderer* renderer, TTF_Font* font, const char* texte, int alpha, int window_w, int window_h) {
    SDL_Color couleur = {255, 255, 0, alpha}; // Jaune

    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, texte, couleur);
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_SetTextureAlphaMod(texture, alpha);

    int tex_w, tex_h;
    SDL_QueryTexture(texture, NULL, NULL, &tex_w, &tex_h);

    SDL_Rect dest = {
        (window_w - tex_w) / 2,
        (window_h - tex_h) / 2,
        tex_w,
        tex_h
    };

    SDL_RenderCopy(renderer, texture, NULL, &dest);

    SDL_FreeSurface(surface);
    SDL_DestroyTexture(texture);
}


bool mettre_a_jour_fondu_message(Uint32 start_time, int* alpha, Uint32 duree_ms) {
    Uint32 elapsed = SDL_GetTicks() - start_time;

    if (elapsed >= duree_ms) {
        *alpha = 0;
        return false; // Ne plus afficher
    }

    float ratio = 1.0f - (float)elapsed / duree_ms;
    *alpha = (int)(255 * ratio);
    return true;
}



void liberer_police(TTF_Font* font) {
    if (font) TTF_CloseFont(font);
    TTF_Quit();
}

void exec_jeu() {
    srand(time(NULL));
    SDL_Init(SDL_INIT_VIDEO);

    int nb_colonnes = 16, nb_lignes = 16;
    int fenetre_width, fenetre_height;

    TTF_Font* font = init_police("../Menu/assets/Polices/rubik/Rubik-Bold.ttf", 80);
    SDL_Window* window = SDL_CreateWindow(
        "Titre",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
        0, 0, // Largeur et hauteur ignorées en plein écran
        SDL_WINDOW_FULLSCREEN_DESKTOP
    );

    SDL_GetWindowSize(window, &fenetre_width, &fenetre_height);

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    
    if (!renderer) {
        fprintf(stderr, "Erreur création renderer\n");
        exit(EXIT_FAILURE);
    }

    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur d'initialisation de SDL_mixer : %s\n", Mix_GetError());
        return;
    }

    if (Mix_Init(MIX_INIT_OGG | MIX_INIT_MP3) == 0) {
        printf("Erreur Mix_Init : %s\n", Mix_GetError());
        return;
    }

    Mix_Chunk* son_coffre = Mix_LoadWAV("./sounds/Chest.mp3");
    if (!son_coffre) {
        printf("Erreur chargement son coffre : %s\n", Mix_GetError());
    }

    Mix_Chunk* son_bouton = Mix_LoadWAV("./sounds/Confirm 1.wav");
    if (!son_bouton) {
        printf("Erreur chargement son coffre : %s\n", Mix_GetError());
    }

    Mix_Chunk* son_sortie = Mix_LoadWAV("./sounds/door.mp3");
    if (!son_bouton) {
        printf("Erreur chargement son coffre : %s\n", Mix_GetError());
    }

    Mix_Chunk* son_pas = Mix_LoadWAV("./sounds/footstep.mp3");
    if (!son_bouton) {
        printf("Erreur chargement son coffre : %s\n", Mix_GetError());
    }

    Mix_Music* musique = Mix_LoadMUS("./musics/horror.mp3");
    if (!musique) {
        printf("Erreur chargement musique : %s\n", Mix_GetError());
    }
    if (musique) {
        Mix_PlayMusic(musique, -1);
    }

    int screen_width, screen_height;
    SDL_GetWindowSize(window, &screen_width, &screen_height);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    SDL_Texture* texture_tile = load_texture_from_image(labyrinth_paths[map_courante], window, renderer);
    SDL_Texture* texture_minotaure = load_texture_from_image("img/Minotaur.png", window, renderer);
    SDL_Texture* texture_soldier = load_texture_from_image(sprites_paths[perso_courant], window, renderer);
    SDL_Texture* tresor = load_texture_from_image("./assets/Treasure/Treasure+.png", window, renderer);
    SDL_Texture* boutons = load_texture_from_image("./assets/Boutons/In_game/boutons.png", window, renderer);
    if (!texture_tile || !texture_minotaure || !texture_soldier || !tresor || !boutons) {
    fprintf(stderr, "Erreur chargement texture\n");
    exit(EXIT_FAILURE);
}

    init_lab_dimensions(screen_width, screen_height, nb_colonnes, nb_lignes); // Largeur, Hauteur, nb colonnes, nb lignes

    SDL_Rect bons[47];
    bons_rectangles(texture_tile, bons, 8, 7);

    Graphe* g = malloc(sizeof(Graphe));
    if (!g) {
        fprintf(stderr, "Erreur malloc Graphe\n");
        exit(EXIT_FAILURE);
    }
    creer_graphe_labyrinth(g);
    if (!g || !g->aretes) {
    fprintf(stderr, "Erreur: g ou g->aretes non alloué\n");
    exit(EXIT_FAILURE);
}

    int nb_res = 0;
    int* score = malloc(NB_NOEUD * sizeof(int));
    kruskal_avec_cycles(g, g->aretes, &nb_res);
    for (int i = 0; i < NB_NOEUD; i++) score[i] = 0;
    creer_tab_score(g, score);
    printf("Nb arêtes : %d\n", g->nb_aretes);  // ou autre nom

    SDL_Texture* lab_texture = SDL_CreateTexture(renderer,
        SDL_PIXELFORMAT_RGBA8888,
        SDL_TEXTUREACCESS_TARGET,
        WINDOW_WIDTH,
        WINDOW_HEIGHT);




    if (!lab_texture) {
        fprintf(stderr, "Erreur création lab_texture\n");
        exit(EXIT_FAILURE);
    }


    SDL_SetRenderTarget(renderer, lab_texture);
    SDL_SetRenderDrawColor(renderer, 175, 175, 175, 255); // Fond gris
    SDL_RenderClear(renderer);
    affichage_tiles(renderer, texture_tile, bons, score);
    SDL_SetRenderTarget(renderer, NULL);


    int prev_col_s = -1; // SERVIRA POUR LE COMPTEUR DE DEPLACEMENTS
    int prev_lig_s = -1;
    // Position et sprite Minotaure et Soldier
    int offset_x = WINDOW_WIDTH / WIDTH_LAB;
    int offset_y = WINDOW_HEIGHT / HEIGHT_LAB;
    SDL_Rect destination_minotaure = {0, 0, offset_x, offset_y};
    SDL_Rect destination_soldier = {
        (WIDTH_LAB - 1) * offset_x,
        (HEIGHT_LAB - 1) * offset_y,
        offset_x,
        offset_y
    };

    int taille_case = (offset_x < offset_y) ? offset_x : offset_y;
    soldier_speed = taille_case / 8;    // 1/8 de case par frame
    if (soldier_speed < 1) soldier_speed = 1;
    minotaur_speed = taille_case / 10;  // 1/10 de case par frame
    if (minotaur_speed < 1) minotaur_speed = 1;

    float soldier_current_speed = soldier_speed;
    float soldier_acceleration_time = 0.0f; // Temps écoulé de déplacement
    const float max_accel_time = 2.5f;      // Temps pour atteindre 2x la vitesse
    Uint32 last_move_time = 0;              // Pour calcul du delta temps




    // POUR Tresor, Bouton, etc.

    Spritesheet sheet = {0};
    sheet.texture = tresor;
    sheet.nb_sprites = 16*16; // Nombre de sprites
    generate_spritesheet_(&sheet, 16, 16); // Fonction qui pour une texture donnée, génère les sprites dans un tableau de rectangles
    SDL_Rect* tresor_ferme = &sheet.rectangles[9*16 + 0];
    SDL_Rect* tresor_ouvert = &sheet.rectangles[9*16 + 1];
    SDL_Rect* porte = &sheet.rectangles[3*16 + 15];

    Spritesheet sheet2 = {0};
    sheet2.texture = boutons;
    sheet2.nb_sprites = 15*10; // Nombre de sprites
    generate_spritesheet_(&sheet2, 15, 10); // Fonction qui pour une texture donnée, génère les sprites dans un tableau de rectangles
    SDL_Rect* bouton_pause = &sheet2.rectangles[15*9 + 10];
    SDL_Rect* bouton_active = &sheet2.rectangles[15*9 + 11];

    IG_Button bouton[1];
    bouton[0] = creer_bouton("../Menu/assets/Boutons/In_game/boutons.png", "Bouton", 0, 0, 16, 16, renderer, window);
    bouton[0].rect_active = *bouton_active;






    // 1. Générer une position aléatoire pour le trésor, bouton ,porte


    int colonne_tresor, ligne_tresor;
    do {
        colonne_tresor = (rand() % nb_colonnes) / 2 + nb_colonnes / 4;
        ligne_tresor   = (rand() % nb_lignes) / 2 + nb_lignes / 4;

    } while ((colonne_tresor == 0 && ligne_tresor == 0) || 
            (colonne_tresor == WIDTH_LAB - 1 && ligne_tresor == HEIGHT_LAB - 1));

    int tresor_x = colonne_tresor * offset_x;
    int tresor_y = ligne_tresor * offset_y;

    int coin = rand() % 2; 
    int colonne_bouton, ligne_bouton;
    if (coin == 0) {
        // Coin supérieur droit
        colonne_bouton = WIDTH_LAB - 1 - rand() % (WIDTH_LAB / 4); 
        ligne_bouton   = rand() % (HEIGHT_LAB / 4);                
    } else {
        // Coin inférieur gauche
        colonne_bouton = rand() % (WIDTH_LAB / 4);                 
        ligne_bouton   = HEIGHT_LAB - 1 - rand() % (HEIGHT_LAB / 4); 
    }

    int colonne_porte, ligne_porte;
    if (coin == 0) {
        // Coin supérieur droit
        colonne_porte =rand() % (WIDTH_LAB / 4); 
        ligne_porte  = HEIGHT_LAB - 1 - rand() % (HEIGHT_LAB / 4);                 
    } else {
        // Coin inférieur gauche
        colonne_porte = WIDTH_LAB - 1 - rand() % (WIDTH_LAB / 4);                 
        ligne_porte  = rand() % (HEIGHT_LAB / 4);   
    }

    int porte_x = colonne_porte * offset_x;
    int porte_y = ligne_porte * offset_y;


    // Empêcher conflit avec le trésor, bouton, porte
    while ((colonne_bouton == colonne_tresor && ligne_bouton == ligne_tresor) ||
        (colonne_bouton == 0 && ligne_bouton == 0) || 
        (colonne_bouton == WIDTH_LAB - 1 && ligne_bouton == HEIGHT_LAB - 1)) {
        
        // Refaire la génération dans la même zone choisie
        if (coin == 0) {
            colonne_bouton = WIDTH_LAB - 1 - rand() % (WIDTH_LAB / 4);
            ligne_bouton   = rand() % (HEIGHT_LAB / 4);
        } else {
            colonne_bouton = rand() % (WIDTH_LAB / 4);
            ligne_bouton   = HEIGHT_LAB - 1 - rand() % (HEIGHT_LAB / 4);
        }
    }

    int bouton_x = colonne_bouton * offset_x;
    int bouton_y = ligne_bouton * offset_y;
    bouton[0].rect.x = bouton_x;
    bouton[0].rect.y = bouton_y;




    bool tresor_ouvert_flag = false;
    bool tresor_visible = true; // Le trésor est visible quand on est dessus
    // bool bouton_visible = false;
    bool bouton_active_flag = false;
    bool tresor_ramasse = false;    
    bool porte_visible = false;
    bool afficher_porte_bouton_par_dessus = false;
    bool bouton_son = true; // Pour jouer le son du bouton une seule fois
    bool door_sound = false;




    // 2. Calculer les positions à l'écran
    
    SDL_Rect state_minotaure[16], state_soldier[16];
    bons_sprite(texture_minotaure, state_minotaure, 4, 5, 1);
    bons_sprite(texture_soldier, state_soldier, 4, 4, 0);

    int i = 0, i2 = 0, j = 0, k = 0, cpt = 0;
    int can_toggle_fullscreen = 1; 
    int is_fullscreen = 0;
    bool running = true;
    SDL_Event e;
    const Uint8 *keystate = SDL_GetKeyboardState(NULL);
    SDL_bool inmovement = SDL_FALSE;
    SDL_bool inmovement2 = SDL_FALSE;

    bool afficher_texte = false;
    bool afficher_defaite = false;
    bool afficher_victoire = false;
    Uint32 temps_fin = 0; // pour stocker l'heure de début de l'affichage
    int alpha_texte = 255; 
    Uint32 texte_start = 0; 
    const Uint32 DUREE_TEXTE = 4000;
    Uint32 tresor_ramasse_timestamp = 0;
    const Uint32 DUREE_TRESOR_VISIBLE = 2500;  // 2 secondes
    // Uint32 debut_affichage_porte_bouton = 0;
    // bool affichage_temporaire_porte_bouton = false;

    int step_sound_counter = 0;
    const int step_sound_interval = 10; // nombre de frames entre chaque son de pas



    int * chemin = NULL;
    int nb_noeuds = 0;

    if(methode == DESTINATION_INCONNUE){
        chemin = malloc((2*NB_NOEUD) * sizeof(int));
        nb_noeuds = 0;
        exploration_destination_inconnue(0, colonne_tresor + ligne_tresor * WIDTH_LAB, score, chemin, &nb_noeuds);
    }

    SDL_Texture* logo = load_texture_from_image("./assets/logo.png", window, renderer);
    int logo_w, logo_h;
    SDL_QueryTexture(logo, NULL, NULL, &logo_w, &logo_h);
    float scale = 1;
    if (logo_w > 0 && logo_h > 0) {
        float scale_x = (float)fenetre_width / (float)logo_w / 2.0f;
        float scale_y = (float)fenetre_height / (float)logo_h / 2.0f;
        scale = scale_x < scale_y ? scale_x : scale_y;
    }

    afficher_ecran_chargement(renderer, logo);

    int deplacements_restants = 0;  // initialisé à 0 (pas de limite par défaut)
    SDL_bool limite_active = SDL_FALSE;  // booléen pour savoir si la limite est activée


    bool cases_deja_vues[WIDTH_LAB * HEIGHT_LAB];
    memset(cases_deja_vues, 0, sizeof(cases_deja_vues));

    SDL_bool end = SDL_FALSE;
    bool tresorfindsoldier = false;
    bool tresorfindminotaur = false;
    bool secondphase = true;

    int indice_chemin = 0;
    int cible_x = destination_minotaure.x;
    int cible_y = destination_minotaure.y;

    int idx = chemin[indice_chemin];
    int x = idx % WIDTH_LAB;
    int y = idx / WIDTH_LAB;
    cible_x = x * (WINDOW_WIDTH / WIDTH_LAB);
    cible_y = y * (WINDOW_HEIGHT / HEIGHT_LAB) - 4;
    bool changement = false;
    bool changement_truc = true;


    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT){
                running = false;
            }
            switch (e.type) {
                case SDL_KEYDOWN:
                    if (e.key.keysym.sym == SDLK_ESCAPE) {
                        running = false;
                    } else if (e.key.keysym.sym == SDLK_F11 && can_toggle_fullscreen) {
                        is_fullscreen = !is_fullscreen;
                        if (is_fullscreen) {
                            SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                        } else {
                            SDL_SetWindowFullscreen(window, 0);
                            SDL_SetWindowMinimumSize(window, 400, 300);
                        }
                     
                    }
                    break;
                case SDL_KEYUP:
                    if (e.key.keysym.sym == SDLK_F11) {
                        can_toggle_fullscreen = 1;
                    }
                    break;
            }
            if (tresor_ouvert_flag) interactions_boutons(bouton, 1, &e, &destination_soldier, &destination_minotaure, offset_x, offset_y, bouton_active, &bouton_active_flag, porte_x, porte_y, &running, &afficher_victoire);
        }

        int col_s, lig_s;
        get_case_from_position(&destination_soldier, offset_x, offset_y, &col_s, &lig_s);
        int mino_col, mino_lig;
        get_case_from_position(&destination_minotaure, offset_x, offset_y, &mino_col, &mino_lig);

        
        if(bouton_active_flag && !limite_active){
            limite_active = SDL_TRUE;
            deplacements_restants = 40;  // par exemple, 10 déplacements max
            printf("Déplacements restants initiaux : %d\n", deplacements_restants);
        }

        // Rayon de détection du minotaure en nombre de cases
        const int rayon_detection = 5;

        int dx = col_s - mino_col;
        int dy = lig_s - mino_lig;
        int distance = sqrt(dx * dx + dy * dy);

        if (distance <= rayon_detection && methode != DESTINATION_CONNUE) {
            // Passe en mode "traque"
            methode = DESTINATION_CONNUE;
            nb_noeuds = 0;

            int cible_idx = col_s + lig_s * WIDTH_LAB;
            int position_actuelle = mino_col + mino_lig * WIDTH_LAB;

            exploration_adaptative(score, position_actuelle, cible_idx, chemin, &nb_noeuds);
            indice_chemin = 0;

            idx = chemin[indice_chemin];
            x = idx % WIDTH_LAB;
            y = idx / WIDTH_LAB;
            cible_x = x * (WINDOW_WIDTH / WIDTH_LAB);
            cible_y = y * (WINDOW_HEIGHT / HEIGHT_LAB) - 4;

            printf("Le minotaure traque le soldat !\n");
        }


        if(tresorfindsoldier == true && secondphase == true){
            secondphase = false;
            nb_noeuds = 0;
            methode = DESTINATION_CONNUE;
            int colonne, ligne;
            get_case_from_position(&destination_minotaure, offset_x, offset_y,&colonne,&ligne);
            exploration_adaptative(score, colonne + ligne * WIDTH_LAB , colonne_bouton + ligne_bouton * WIDTH_LAB, chemin, &nb_noeuds);
            indice_chemin = 0;
            cible_x = destination_minotaure.x;
            cible_y = destination_minotaure.y;
            minotaur_speed *= 1.5;

            idx = chemin[indice_chemin];
            x = idx % WIDTH_LAB;
            y = idx / WIDTH_LAB;
            cible_x = x * (WINDOW_WIDTH / WIDTH_LAB);
            cible_y = y * (WINDOW_HEIGHT / HEIGHT_LAB) - 4;
        }if(tresorfindsoldier == true && end == SDL_TRUE){
            afficher_defaite = true;
            temps_fin = SDL_GetTicks();        }

        if(end == SDL_TRUE && tresorfindsoldier == false){
            end = SDL_FALSE;
            if(methode == DESTINATION_INCONNUE){
                nb_noeuds = 0;
                methode = DESTINATION_CONNUE;
                exploration_adaptative(score, colonne_tresor + ligne_tresor * WIDTH_LAB, colonne_porte + ligne_porte * WIDTH_LAB, chemin, &nb_noeuds);
                indice_chemin = 0;
                cible_x = destination_minotaure.x;
                cible_y = destination_minotaure.y;
                Uint32 current_time = SDL_GetTicks(); // en millisecondes
                float delta_time = (current_time - last_move_time) / 1000.0f; // en secondes
                last_move_time = current_time;

                // Détection du mouvement (ex : si soldier suit un chemin)
                if (col_s != prev_col_s || lig_s != prev_lig_s) {
                    soldier_acceleration_time += delta_time;

                    // Cap à 2.5 secondes
                    if (soldier_acceleration_time > max_accel_time)
                        soldier_acceleration_time = max_accel_time;

                    // Interpolation linéaire entre soldier_speed et 2x soldier_speed
                    float accel_ratio = soldier_acceleration_time / max_accel_time;
                    soldier_current_speed = soldier_speed + (soldier_speed * accel_ratio);

                } else {
                    // Réinitialisation dès arrêt
                    soldier_acceleration_time = 0.0f;
                    soldier_current_speed = soldier_speed;
                }

                tresorfindminotaur = true;

                idx = chemin[indice_chemin];
                x = idx % WIDTH_LAB;
                y = idx / WIDTH_LAB;
                cible_x = x * (WINDOW_WIDTH / WIDTH_LAB);
                cible_y = y * (WINDOW_HEIGHT / HEIGHT_LAB) - 4;
            }
        }


        suivre_chemin(&destination_minotaure, &end, &inmovement, nb_noeuds, &j, chemin, &indice_chemin, &cible_x, &cible_y);
        

        if (bouton_active_flag) {
            if(tresorfindminotaur){
                afficher_defaite = true;
                temps_fin = SDL_GetTicks();        
            }
            // Vérifie si le soldat a changé de case
            if (col_s != prev_col_s || lig_s != prev_lig_s) {
                deplacements_restants--;
                printf("Déplacements restants : %d\n", deplacements_restants);
            }
            // Met à jour les cases précédentes
            prev_col_s = col_s;
            prev_lig_s = lig_s;
        }

        if (deplacements_restants < 0) {printf("vous être arrivés à cours de déplacements, vous avez perdu"); running = false;}

        // Si le joueur est sur la case du trésor
        if ((col_s == colonne_tresor && lig_s == ligne_tresor)||(mino_col == colonne_tresor && mino_lig == ligne_tresor)) {
            if(col_s == colonne_tresor && lig_s == ligne_tresor){
                tresorfindsoldier = true;
            }
            if (!tresor_ouvert_flag) {
                if (son_coffre) Mix_PlayChannel(-1, son_coffre, 0);
                tresor_ouvert_flag = true;
                tresor_visible = true;

                if (!tresor_ramasse) {
                    tresor_ramasse = true;
                    tresor_ramasse_timestamp = SDL_GetTicks();  // timer pour disparition du trésor
                    afficher_texte = true;
                    alpha_texte = 255;
                    texte_start = SDL_GetTicks();
                    changement = true;

                    // === Nouveau bloc ===
                    afficher_porte_bouton_par_dessus = true;
                    tresor_ramasse_timestamp = SDL_GetTicks();
                }

            }
        }

        if (destination_soldier.x == porte_x && destination_soldier.y == porte_y) {
            if(tresorfindsoldier == true){
                afficher_victoire = true;
                temps_fin = SDL_GetTicks(); // démarrer le timer
            }
            if (!door_sound) {
                if (son_sortie) Mix_PlayChannel(-1, son_sortie, 0);
                door_sound = true; // empêche de rejouer à chaque frame
            }
        } else {
            door_sound = false; // reset si on quitte la porte (si possible)
        }


        // Délai d'affichage du trésor après ramassage
        if (tresor_ramasse && tresor_visible) {
            Uint32 maintenant = SDL_GetTicks();
            if (maintenant - tresor_ramasse_timestamp >= DUREE_TRESOR_VISIBLE) {
                tresor_visible = false;
                
            }
        }

        // Mise à jour du flag d’affichage au-dessus du noir
        if (afficher_porte_bouton_par_dessus) {
            Uint32 maintenant = SDL_GetTicks();
            if (maintenant - tresor_ramasse_timestamp > 5000) {
                afficher_porte_bouton_par_dessus = false;
            }
        }



        if (changement && changement_truc){
            musique = Mix_LoadMUS("./musics/spooky.mp3");
            if (!musique) {
                printf("Erreur chargement musique : %s\n", Mix_GetError());
            }
            if (musique) {
                Mix_PlayMusic(musique, -1);
            }
            changement_truc = false;

        }

        SDL_RenderCopy(renderer, lab_texture, NULL, NULL);

        // D’abord le trésor
        if (tresor_visible) {
            if (tresor_ouvert_flag) {
                afficher_tresor_bouton_porte(renderer, sheet.texture, tresor_ouvert, tresor_x, tresor_y, offset_x, offset_y);
            } else {
                afficher_tresor_bouton_porte(renderer, sheet.texture, tresor_ferme, tresor_x, tresor_y, offset_x, offset_y);
            }
        }

        // --- Affichage permanent en-dessous du noir ---
        if (tresor_ramasse && porte_visible) {
            afficher_tresor_bouton_porte(renderer, sheet.texture, porte, porte_x, porte_y, offset_x, offset_y);
        }
        if (tresor_ramasse) {
            if (bouton_active_flag && bouton_son) {
                if (son_bouton) Mix_PlayChannel(-1, son_bouton, 0);
                bouton_son = false; // Pour ne pas jouer le son à chaque frame
                afficher_tresor_bouton_porte(renderer, sheet2.texture, bouton_active, bouton_x, bouton_y, offset_x, offset_y);
            } else {
                afficher_tresor_bouton_porte(renderer, sheet2.texture, bouton_pause, bouton_x, bouton_y, offset_x, offset_y);
            }
        }

        // --- Champ de vision (le noir) ---
        afficher_vision_line_of_sight_cercle(renderer, &destination_soldier, 150);
        // Désactiver l'affichage par-dessus après 5 secondes


        if (tresor_ramasse){
            porte_visible = true;
        }

        // éléments doivent être visibles au-dessus du noir (pendant 5 sec)
        if (afficher_porte_bouton_par_dessus) {
            if (tresor_ramasse && porte_visible) {
                afficher_tresor_bouton_porte(renderer, sheet.texture, porte, porte_x, porte_y, offset_x, offset_y);
            }

            if (tresor_ramasse) {
                if (bouton_active_flag) {
                    if(tresorfindsoldier == false){
                        afficher_victoire = true;
                        temps_fin = SDL_GetTicks();                   }
                    afficher_tresor_bouton_porte(renderer, sheet2.texture, bouton_active, bouton_x, bouton_y, offset_x, offset_y);
                } else {
                    afficher_tresor_bouton_porte(renderer, sheet2.texture, bouton_pause, bouton_x, bouton_y, offset_x, offset_y);
                }
            }
        }



        


        // Ensuite les personnages (au-dessus)
        SDL_RenderCopy(renderer, texture_minotaure, &state_minotaure[j * 4 + i], &destination_minotaure);
        SDL_RenderCopy(renderer, texture_soldier, &state_soldier[k * 4 + i2], &destination_soldier);
        if (deplacements_restants > 0 || !bouton_active_flag)
            deplacement_et_collisions(&destination_soldier, &inmovement2, soldier_current_speed, &k, score, keystate);
        else
            inmovement2 = 0;
        if (inmovement2) {
            step_sound_counter++;
            if (step_sound_counter >= step_sound_interval) {
                if (son_pas) Mix_PlayChannel(-1, son_pas, 0);
                step_sound_counter = 0;
            }
        } else {
            // reset le compteur si on ne bouge pas
            step_sound_counter = step_sound_interval;
        }

        if (afficher_texte) {
            afficher_texte = mettre_a_jour_fondu_message(texte_start, &alpha_texte, DUREE_TEXTE);
            afficher_message(renderer, font, "Trésor récupéré !", alpha_texte, WINDOW_WIDTH, WINDOW_HEIGHT);
            // METTRE UN EFFET SONORE
        }
        if (afficher_victoire) {
            afficher_victoire = mettre_a_jour_fondu_message(temps_fin, &alpha_texte, 3000);
            afficher_message(renderer, font, "Victoire !", alpha_texte, WINDOW_WIDTH, WINDOW_HEIGHT);

            if (SDL_GetTicks() - temps_fin > 3000) { // 3 secondes d'attente
                running = false;
            }
        }

        if (afficher_defaite) {
            afficher_defaite = mettre_a_jour_fondu_message(temps_fin, &alpha_texte, 3000);
            afficher_message(renderer, font, "Défaite !", alpha_texte, WINDOW_WIDTH, WINDOW_HEIGHT);

            if (SDL_GetTicks() - temps_fin > 3000) { // 3 secondes d'attente
                running = false;
            }
        }


        cpt++;
        if (cpt == 4) {
            if (inmovement){
                i = (i + 1) % 4;
                cpt = 0;
            } if (inmovement2){
                i2 = (i2 + 1) % 4;
                cpt = 0;
            }
        }

        
        

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }


    liberer_police(font);
    // Libérations
    free(g->aretes);
    free(g);
    free(score);
    SDL_DestroyTexture(lab_texture);
    SDL_DestroyTexture(texture_tile);
    SDL_DestroyTexture(texture_minotaure);
    SDL_DestroyTexture(texture_soldier);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return;
}

