#ifndef PARTIE_SDL_H
#define PARTIE_SDL_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdbool.h>


#define NBIMAGES 47


typedef enum {
    DESTINATION_CONNUE = 0,
    DESTINATION_INCONNUE = 1
} Methode;


extern float soldier_speed;
extern float minotaur_speed;
extern Methode methode;




// Enumération pour les méthodes de résolution
// typedef enum {
//     M_BFS = 0,
//     M_DJIKSTRA = 1,
//     M_A_STAR = 2,
//     DESTINATION_CONNUE = 3,
//     DESTINATION_INCONNUE = 4
// } Methode;

// Structure pour les boutons d'interface graphique
typedef struct IG_Button {
    SDL_Rect rect;
    SDL_Rect rect_active;
    char nom[50];
    SDL_Texture* texture;
    SDL_bool dessus;
    SDL_bool visible;
} IG_Button;

// Fonctions d'affichage et de gestion du labyrinthe
void tracer_mur(SDL_Renderer* renderer, int i, int j, int nord, int est, int sud, int ouest, int tile_largeur, int tile_hauteur);
void tracer_case_transparente(SDL_Renderer* renderer, int i, int j, int tile_largeur, int tile_hauteur, Uint8 opacity);
void affichage_traits(SDL_Renderer* renderer, int* score);
SDL_Rect* generate_spritesheet(SDL_Texture* texture, int cols, int rows);
void bons_sprite(SDL_Texture* texture, SDL_Rect bonnes_textures[16], int cols, int rows, int colbase);
void bons_rectangles(SDL_Texture* texture, SDL_Rect* bonnes_textures, int cols, int rows);
SDL_Rect affichage_bon_tile(SDL_Rect* textures, int* score, int i, int j);
void affichage_tiles(SDL_Renderer* renderer, SDL_Texture* texture, SDL_Rect bonnes_textures[47], int* score);
void affichage_carres_transparents(SDL_Renderer* renderer, S* resultat, int window_width, int window_height);
void affichage_plus_court_chemin(SDL_Renderer* renderer, int* chemin, int taille_chemin, int window_width, int window_height, SDL_Color couleur, int decalage_couleur);

// Fonctions utilitaires
void end_sdl(char ok, const char* msg, SDL_Window* window, SDL_Renderer* renderer);
SDL_Texture* load_texture_from_image(char* file_image_name, SDL_Window* window, SDL_Renderer* renderer);
void plus_court_chemin(S* resultat, int pos0x, int pos0y, int pos1x, int pos1y, int* chemin, int* score, int* nb_noeuds);
void plus_court_chemin_A_star(AStarState* state, int origine, int but, int* chemin, int* nb_noeuds);
void inverser_chemin(int* chemin, int taille);
void suivre_chemin(SDL_Rect* destination, SDL_bool* end, SDL_bool* inmovement, int nb_noeuds, int* j, int* chemin, int* indice_chemin, int* cible_x, int* cible_y);
void deplacement_et_collisions(SDL_Rect* destination_soldier, SDL_bool* inmovement2, float soldier_current_speed, int* k, int* score, const Uint8* keystate);
void afficher_vision_line_of_sight_cercle(SDL_Renderer* renderer, SDL_Rect* destination, int rayon_vision);
void get_case_from_position(SDL_Rect* rect, int offset_x, int offset_y, int* col, int* lig);

// IG_Button
IG_Button creer_bouton(char* image, const char* nom, int x, int y, int w, int h, SDL_Renderer* renderer, SDL_Window* window);
void afficher_texture_adaptee(SDL_Renderer* renderer, SDL_Texture* texture, int offset_y, int offset_x, float scale);
void afficher_tresor_bouton_porte(SDL_Renderer* renderer, SDL_Texture* texture, SDL_Rect* sprite_source, int x, int y, int case_w, int case_h);
void interactions_boutons(IG_Button* bouton, int count, SDL_Event* event,
                          SDL_Rect* destination_soldier, SDL_Rect* destination_minotaure,
                          int offset_x, int offset_y, SDL_Rect* bouton_active,
                          bool* bouton_active_flag, int porte_x, int porte_y, bool *running);

// Police et messages
TTF_Font* init_police(const char* path, int taille);
void afficher_message(SDL_Renderer* renderer, TTF_Font* font, const char* texte, int alpha, int window_w, int window_h);
bool mettre_a_jour_fondu_message(Uint32 start_time, int* alpha, Uint32 duree_ms);
void liberer_police(TTF_Font* font);

// Fonction principale du jeu
void exec_jeu(void);

#endif