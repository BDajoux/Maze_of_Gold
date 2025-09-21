#ifndef MENU_H
#define MENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>

#include <stdbool.h>


typedef struct {
    SDL_Rect rect;
    SDL_Texture* texture;
    SDL_Texture* texture_dessus;
    const char* nom;
    bool dessus;
} Bouton;

typedef struct {
    SDL_Rect* rectangles;
    int nb_sprites;
    SDL_Texture* texture;
} Spritesheet;

typedef struct {
    int* frame_indices;
    int nb_frames;
    int current_frame;
    Uint32 last_time;
    int frame_delay;
    const char* current_animation; // <= nouvelle variable
} AnimationState;


void end_sdl(char ok, const char* msg, SDL_Window* window, SDL_Renderer* renderer);
SDL_Texture* load_texture_from_image(char* file_image_name, SDL_Window* window, SDL_Renderer* renderer);
Bouton creer_bouton_menu(char* image, char* image_hover, const char* nom, int x, int y, int w, int h, SDL_Renderer* renderer, SDL_Window* window);
void affichage_boutons(SDL_Renderer* renderer, Bouton* boutons, int cpt);
void afficher_texture_adaptee(SDL_Renderer* renderer, SDL_Texture* texture, int offset_y, int offset_x, float scale);
void interactions_boutons_menu(Bouton* boutons, int count, SDL_Event* event, int* etat_ecran, int* perso_courant, int* niveau_courant, int* map_courante, Mix_Chunk* son_clic, Mix_Chunk* son_confirm, Mix_Chunk* son_erreur);
void render_background_parallax(SDL_Texture** backgrounds, float* offsets, SDL_Window* window, SDL_Renderer* renderer);
void update_layout(int window_w, int window_h, int w_mc, int h_mc, int lab_w, int lab_h,
    int* lab_offset_x, int* lab_offset_y, float* scale, float* scale_lab, int* offset_x, int* offset_y, Bouton* boutons_menu,Bouton* boutons_persos, Bouton* boutons_niveaux, Bouton* boutons_map, Bouton* bouton_son_on, Bouton* bouton_son_off, int* sprite_x, int* sprite_y, float* sprite_zoom);
void changer_ecran(int* etat_ecran, int nouvel_ecran);
void afficher_menu(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on);
void afficher_persos(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on);
void generate_spritesheet_(Spritesheet* s, int cols, int rows);
void set_animation(Spritesheet* sheet, AnimationState* anim,
                   char* texture_path, int cols, int rows,
                   int* frames, int nb_frames,
                   SDL_Window* window, SDL_Renderer* renderer,
                   const char* anim_name);

void animate(Spritesheet* sheet, AnimationState* anim, SDL_Window* window, SDL_Renderer* renderer, float zoom, float player_y, int x, int y);
void afficher_texte_sprite(SDL_Renderer* renderer, TTF_Font* font, const char* texte, SDL_Color color, int sprite_x, int sprite_y, float sprite_zoom, int sprite_size);
SDL_Texture* creer_texture_texte(SDL_Renderer* renderer, TTF_Font* font, const char* texte, SDL_Color color, int* out_w, int* out_h);
TTF_Font* ouvrir_police_adaptee(const char* chemin_police, float sprite_zoom, int taille_base);
void afficher_choix_niveau(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on);
void afficher_choix_carte(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on);
int exec_menu(void);

#endif