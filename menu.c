#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "menu.h"
#include "globals.h"
#include "Recherches.h"


SDL_Rect* decoupage(SDL_Texture* texture, int cols, int rows) { // Pour identifier les sources des "rectangles" de la texture si nécessaire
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

Bouton creer_bouton_menu(char* image, char* image_hover, const char* nom, int x, int y, int w, int h, SDL_Renderer* renderer, SDL_Window* window) {
    SDL_Texture* bouton = load_texture_from_image(image, window, renderer);
    SDL_Texture* bouton_hover = load_texture_from_image(image_hover, window, renderer);


    Bouton btn = {
        .rect = {x, y, w, h},
        .texture = bouton,
        .nom = nom,
        .texture_dessus = bouton_hover,
        .dessus = false
    };
    return btn;
}

void affichage_boutons(SDL_Renderer* renderer, Bouton* boutons, int cpt) {
    for (int i = 0; i < cpt; i++) {
        SDL_Texture* texture = boutons[i].dessus ? boutons[i].texture_dessus : boutons[i].texture;
        SDL_RenderCopy(renderer, texture, NULL, &boutons[i].rect);
    }
}

void afficher_texture(SDL_Renderer* renderer, SDL_Texture* texture, int x, int y) {
    SDL_Rect dest;
    dest.x = x;
    dest.y = y;

    SDL_QueryTexture(texture, NULL, NULL, &dest.w, &dest.h);

    SDL_RenderCopy(renderer, texture, NULL, &dest);
}

void afficher_texture_redim(SDL_Renderer* renderer, SDL_Texture* texture, int x, int y, int w, int h) {
    SDL_Rect dest = { x, y, w, h };
    SDL_RenderCopy(renderer, texture, NULL, &dest);
}


void interactions_boutons_menu(Bouton* boutons, int count, SDL_Event* event, int* etat_ecran, int* perso_courant, int* niveau_courant, int* map_courante, Mix_Chunk* son_clic, Mix_Chunk* son_confirm, Mix_Chunk* son_erreur) {
    int x, y;
    SDL_GetMouseState(&x, &y);

    for (int i = 0; i < count; i++) {
        Bouton* b = &boutons[i];
        b->dessus = (x >= b->rect.x && x <= b->rect.x + b->rect.w &&
                      y >= b->rect.y && y <= b->rect.y + b->rect.h); // on check si on est dans les limites du rectangle

        if (b->dessus && event->type == SDL_MOUSEBUTTONDOWN && event->button.button == SDL_BUTTON_LEFT) {
            if (strcmp(b->nom, "OK") == 0 || strcmp(b->nom, "Start") == 0 || strcmp(b->nom, "Play") == 0) {
                if (son_confirm) Mix_PlayChannel(-1, son_confirm, 0);
            } else if (strcmp(b->nom, "Home") == 0) {
                if (son_erreur) Mix_PlayChannel(-1, son_erreur, 0);
            } else {
                if (son_clic) Mix_PlayChannel(-1, son_clic, 0);
            }
            printf("Bouton '%s' cliqué !\n", b->nom);
            if (strcmp(b->nom, "Son") == 0) {
                if (son_on) {
                    Mix_VolumeMusic(0); // Coupe le son
                    son_on = 0;
                } else {
                    Mix_VolumeMusic(MIX_MAX_VOLUME); // Remet le son
                    son_on = 1;
                }
            }
            if (strcmp(b->nom, "Play") == 0) {
                printf("Démarrer le jeu !\n");
                changer_ecran(etat_ecran, 1); // 1 = écran de jeu
            }
            if (strcmp(b->nom, "Home") == 0) {
                printf("Retour écran d'avant\n");
                changer_ecran(etat_ecran, *etat_ecran-1); // 1 = écran de jeu
            }
            if (strcmp(b->nom, "OK") == 0) {
                if (strcmp(sprites_noms[*perso_courant], "Minotaure") == 0){
                    printf("Personnage non sélectionnable\n"); 
                }
                else{
                changer_ecran(etat_ecran, *etat_ecran+1); }
            }
            if (strcmp(b->nom, "Start") == 0) {
                changer_ecran(etat_ecran, *etat_ecran+1); 
                if (*etat_ecran == 4) { // Démarrer le jeu
                    printf("Démarrer le jeu avec le personnage %s, la difficulté %s et la map %s\n",
                           sprites_noms[*perso_courant], niveaux_noms[*niveau_courant], map_noms[*map_courante]);
                    // Ici tu peux mettre le code pour démarrer le jeu
                    // déjà on ferme la fenêtre et le rendu dans le main quand etat_ecran == 4, puis on lance les nouveaux
                }
            }
            if (*etat_ecran == 1) { // Sélection personnage
                
                if (strcmp(b->nom, "Flèche gauche") == 0) {
                    *perso_courant = (*perso_courant - 1 + NB_PERSOS) % NB_PERSOS;
                    printf("Personnage choisi : %s\n", sprites_noms[*perso_courant]);
                }
                if (strcmp(b->nom, "Flèche droite") == 0) {
                    *perso_courant = (*perso_courant + 1) % NB_PERSOS;
                    printf("Personnage choisi : %s\n", sprites_noms[*perso_courant]);
                }
            }
            if (*etat_ecran == 2) { // Sélection difficulté
                if (strcmp(b->nom, "Flèche gauche") == 0) {
                    *niveau_courant = (*niveau_courant - 1 + NB_NIVEAUX) % NB_NIVEAUX;
                    printf("Difficulté choisie : %s\n", niveaux_noms[*niveau_courant]);
                }
                if (strcmp(b->nom, "Flèche droite") == 0) {
                    *niveau_courant = (*niveau_courant + 1) % NB_NIVEAUX;
                    printf("Difficulté choisie : %s\n", niveaux_noms[*niveau_courant]);
                }
            }
            if (*etat_ecran == 3) { // Sélection map
                if (strcmp(b->nom, "Flèche gauche") == 0) {
                    *map_courante = (*map_courante - 1 + NB_LABYRINTHES) % NB_LABYRINTHES;
                    printf("Map choisie : %s\n", map_noms[*map_courante]);
                }
                if (strcmp(b->nom, "Flèche droite") == 0) {
                    *map_courante = (*map_courante + 1) % NB_LABYRINTHES;
                    printf("Map choisie : %s\n", map_noms[*map_courante]);
                }
            }
        }
    }
}

void render_background_parallax(SDL_Texture** backgrounds, float* offsets, SDL_Window* window, SDL_Renderer* renderer) {
    SDL_Rect window_dimensions = {0};
    SDL_GetWindowSize(window, &window_dimensions.w, &window_dimensions.h);

    for (int i = 0; i < NB_BACKGROUND; i++) {
        int tex_w, tex_h;
        SDL_QueryTexture(backgrounds[i], NULL, NULL, &tex_w, &tex_h);

        float scale_y = (float)window_dimensions.h / tex_h;
        int scaled_w = (int)(tex_w * scale_y);
        int scaled_h = window_dimensions.h;

        int start_x = ((int)offsets[i]) % scaled_w;
        if (start_x < 0) start_x += scaled_w;

        for (int x = -start_x; x < window_dimensions.w; x += scaled_w) {
            SDL_Rect src = {0, 0, tex_w, tex_h};
            SDL_Rect dest = {x, 0, scaled_w, scaled_h};
            SDL_RenderCopy(renderer, backgrounds[i], &src, &dest);
        }
    }
}

void update_layout(int window_w, int window_h,int w_mc, int h_mc, int w_lab, int h_lab, int* lab_offset_x, int* lab_offset_y, float* scale, float* scale_lab, int* offset_x, int* offset_y, Bouton* boutons_menu, Bouton* boutons_persos, Bouton* boutons_niveaux, Bouton* boutons_map, Bouton* bouton_son_on, Bouton* bouton_son_off, int* sprite_x, int* sprite_y, float* sprite_zoom) {
    // TAILLES DE TOUTES LES TEXTURES
    const int play_w_base = 640, play_h_base = 332; // Pareil pour OK
    const int son_w_base = 80, son_h_base = 83;
    const int home_w_base = 320, home_h_base = 332;
    const int fleche_w_base = 320, fleche_h_base = 332;

    // Scale texture principale (garde le ratio)
    float scale_x = (float)window_w / (float)w_mc / 1.3f; // Divisé par 2 pour l'adapter à la taille de la fenêtre
    float scale_y = (float)window_h / (float)h_mc / 1.3f; // Divisé par 2 pour l'adapter à la taille de la fenêtre
    *scale = scale_x < scale_y ? scale_x : scale_y;
    *offset_x = (window_w - w_mc * (*scale)) / 2;
    *offset_y = (window_h - h_mc * (*scale)*1.35) ;

    

    // Bouton Play centré en bas
    float scale_play = fmin((float)window_w / (3 * play_w_base), (float)window_h / (5 * play_h_base));
    int play_w = play_w_base * scale_play;
    int play_h = play_h_base * scale_play;
    boutons_menu[0].rect.w = play_w;
    boutons_menu[0].rect.h = play_h;
    boutons_menu[0].rect.x = (window_w - play_w) / 2;
    boutons_menu[0].rect.y = window_h - play_h - 100;

    // Bouton Flèche gauche milieu
    float scale_gauche = fmin((float)window_w / (18 * fleche_w_base), (float)window_h / (12 * fleche_h_base));
    int gauche_w = fleche_w_base * scale_gauche;
    int gauche_h = fleche_h_base * scale_gauche;
    boutons_persos[0].rect.w = gauche_w;
    boutons_persos[0].rect.h = gauche_h;
    boutons_persos[0].rect.x = (window_w - gauche_w) / 2 - gauche_w - 10;
    boutons_persos[0].rect.y = (window_h - gauche_h) / 1.5;

    // Bouton Flèche droite milieu
    float scale_droite = fmin((float)window_w / (18 * fleche_w_base), (float)window_h / (12 * fleche_h_base));
    int droite_w = fleche_w_base * scale_droite;
    int droite_h = fleche_h_base * scale_droite;
    boutons_persos[1].rect.w = droite_w;
    boutons_persos[1].rect.h = droite_h;
    boutons_persos[1].rect.x = (window_w + droite_w) / 2 + 10;
    boutons_persos[1].rect.y = (window_h - droite_h) / 1.5;

    // Bouton Son en bas à gauche
    float scale_son = fmin((float)window_w / (18 * son_w_base), (float)window_h / (12 * son_h_base));
    int son_w = son_w_base * scale_son;
    int son_h = son_h_base * scale_son;
    bouton_son_on->rect.w = bouton_son_off->rect.w = son_w;
    bouton_son_on->rect.h = bouton_son_off->rect.h = son_h;
    bouton_son_on->rect.x = bouton_son_off->rect.x = 40;
    bouton_son_on->rect.y = bouton_son_off->rect.y = window_h - son_h - 30;

    // Bouton Home en bas à droite
    float scale_home = fmin((float)window_w / (18 * home_w_base), (float)window_h / (12 * home_h_base));
    int home_w = home_w_base * scale_home;
    int home_h = home_h_base * scale_home;
    boutons_persos[2].rect.w = home_w;
    boutons_persos[2].rect.h = home_h;
    boutons_persos[2].rect.x = window_w - home_w - 40;
    boutons_persos[2].rect.y = window_h - home_h - 30;

    // MINOTAURE

    if (sprite_zoom) {
    *sprite_zoom = ((float)window_h * 0.2f) / 32.0f;
    }

    if (sprite_x && sprite_y && sprite_zoom) {
    int sprite_size = 32 * (*sprite_zoom); // 32 = taille du sprite minotaure
    *sprite_x = (window_w - sprite_size) / 2;
    *sprite_y = (window_h - sprite_size) / 2.25;}

    // BOUTON OK en bas au milieu
    // BOUTON OK en bas au milieu
    float scale_ok = fmin((float)window_w / (3 * play_w_base), (float)window_h / (5 * play_h_base));
    int ok_w = play_w_base * scale_ok;
    int ok_h = play_h_base * scale_ok;
    if (boutons_persos) {
        boutons_persos[3].rect.w = ok_w;
        boutons_persos[3].rect.h = ok_h;
        boutons_persos[3].rect.x = (window_w - ok_w) / 2;
        boutons_persos[3].rect.y = window_h - ok_h - 40; // Ajuste le "40" pour la marge basse souhaitée
    }

     // Bouton Flèche gauche milieu

    boutons_niveaux[0].rect.w = gauche_w;
    boutons_niveaux[0].rect.h = gauche_h;
    boutons_niveaux[0].rect.x = (window_w - gauche_w) / 2 - gauche_w - 10;
    boutons_niveaux[0].rect.y = (window_h - gauche_h) / 1.5;

    // Bouton Flèche droite milieu

    boutons_niveaux[1].rect.w = droite_w;
    boutons_niveaux[1].rect.h = droite_h;
    boutons_niveaux[1].rect.x = (window_w + droite_w) / 2 + 10;
    boutons_niveaux[1].rect.y = (window_h - droite_h) / 1.5;

    // Bouton Home en bas à droite
    boutons_niveaux[2].rect.w = home_w;
    boutons_niveaux[2].rect.h = home_h;
    boutons_niveaux[2].rect.x = window_w - home_w - 40;
    boutons_niveaux[2].rect.y = window_h - home_h - 30;

    if (boutons_niveaux) {
        boutons_niveaux[3].rect.w = ok_w;
        boutons_niveaux[3].rect.h = ok_h;
        boutons_niveaux[3].rect.x = (window_w - ok_w) / 2;
        boutons_niveaux[3].rect.y = window_h - ok_h - 40; // Ajuste le "40" pour la marge basse souhaitée
    }

    if (boutons_map) {
        boutons_map[3].rect.w = ok_w;
        boutons_map[3].rect.h = ok_h;
        boutons_map[3].rect.x = (window_w - ok_w) / 2;
        boutons_map[3].rect.y = window_h - ok_h - 40; // Ajuste le "40" pour la marge basse souhaitée
    }

     // Bouton Flèche gauche milieu

    boutons_map[0].rect.w = gauche_w;
    boutons_map[0].rect.h = gauche_h;
    boutons_map[0].rect.x = (window_w - gauche_w) / 2 - gauche_w - 10;
    boutons_map[0].rect.y = (window_h - gauche_h) / 1.4;

    // Bouton Flèche droite milieu

    boutons_map[1].rect.w = droite_w;
    boutons_map[1].rect.h = droite_h;
    boutons_map[1].rect.x = (window_w + droite_w) / 2 + 10;
    boutons_map[1].rect.y = (window_h - droite_h) / 1.4;

    // Bouton Home en bas à droite
    boutons_map[2].rect.w = home_w;
    boutons_map[2].rect.h = home_h;
    boutons_map[2].rect.x = window_w - home_w - 40;
    boutons_map[2].rect.y = window_h - home_h - 30;

    scale_x = (float)window_w / (float)w_lab / 1.4f; // Divisé par 2 pour l'adapter à la taille de la fenêtre
    scale_y = (float)window_h / (float)h_lab / 1.4f; // Divisé par 2 pour l'adapter à la taille de la fenêtre
    *scale_lab = scale_x < scale_y ? scale_x : scale_y;
    *lab_offset_x = (window_w - w_lab * (*scale)) / 2;
    *lab_offset_y = (window_h - h_lab * (*scale)*1.887) ;

}

void changer_ecran(int* etat_ecran, int nouvel_ecran) {
    if (etat_ecran) {
        *etat_ecran = nouvel_ecran;
    }
}

TTF_Font* ouvrir_police_adaptee(const char* chemin_police, float sprite_zoom, int taille_base) {
    int font_size = (int)(sprite_zoom * taille_base);
    if (font_size < 10) font_size = 10; // Taille minimale
    return TTF_OpenFont(chemin_police, font_size);
}

void afficher_menu(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on) {
    affichage_boutons(renderer, boutons, nb_boutons);
    if (son_on)
        affichage_boutons(renderer, bouton_son_on, 1);
    else
        affichage_boutons(renderer, bouton_son_off, 1);
}

void afficher_persos(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on) {
    
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150); // 180 = opacité (~70%)
    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    SDL_Rect overlay = {0, 0, w, h};
    SDL_RenderFillRect(renderer, &overlay);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    affichage_boutons(renderer, boutons, nb_boutons);
    if (son_on)
        affichage_boutons(renderer, bouton_son_on, 1);
    else
        affichage_boutons(renderer, bouton_son_off, 1);
}

void generate_spritesheet_(Spritesheet* s, int cols, int rows) {
    if (!s || !s->texture || cols <= 0 || rows <= 0) return;

    int tex_w, tex_h;
    SDL_QueryTexture(s->texture, NULL, NULL, &tex_w, &tex_h);

    int sprite_w = tex_w / cols;
    int sprite_h = tex_h / rows;

    s->nb_sprites = cols * rows;
    s->rectangles = malloc(sizeof(SDL_Rect) * s->nb_sprites);

    int index = 0;
    for (int row = 0; row < rows; ++row) {
        for (int col = 0; col < cols; ++col) {
            s->rectangles[index].x = col * sprite_w;
            s->rectangles[index].y = row * sprite_h;
            s->rectangles[index].w = sprite_w;
            s->rectangles[index].h = sprite_h;
            ++index;
        }
    }
}

SDL_Texture* creer_texture_texte(SDL_Renderer* renderer, TTF_Font* font, const char* texte, SDL_Color color, int* out_w, int* out_h) {
    SDL_Surface* surface = TTF_RenderUTF8_Blended(font, texte, color);
    if (!surface) return NULL;
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    if (out_w) *out_w = surface->w;
    if (out_h) *out_h = surface->h;
    SDL_FreeSurface(surface);
    return texture;
}

void set_animation(Spritesheet* sheet, AnimationState* anim, char* texture_path, int cols, int rows, int* frames, int nb_frames, SDL_Window* window, SDL_Renderer* renderer, const char* anim_name) {
    if (anim->current_animation && strcmp(anim->current_animation, anim_name) == 0) {
        return;
    }

    if (sheet->texture) SDL_DestroyTexture(sheet->texture);
    if (sheet->rectangles) free(sheet->rectangles);
    if (anim->frame_indices) free(anim->frame_indices);

    sheet->texture = load_texture_from_image(texture_path, window, renderer);
    generate_spritesheet_(sheet, cols, rows);

    anim->frame_indices = malloc(nb_frames * sizeof(int));
    memcpy(anim->frame_indices, frames, nb_frames * sizeof(int));

    anim->nb_frames = nb_frames;
    anim->current_frame = 0;
    anim->last_time = SDL_GetTicks();
    anim->frame_delay = 200;
    anim->current_animation = anim_name;
}

void animate(Spritesheet* sheet, AnimationState* anim, SDL_Window* window, SDL_Renderer* renderer, float zoom, float player_y, int x, int y) {
    if (!sheet || !anim || !sheet->texture) return;

    int frame_index = anim->frame_indices[anim->current_frame];
    SDL_Rect source = sheet->rectangles[frame_index];

    SDL_Rect window_dimensions;
    SDL_GetWindowSize(window, &window_dimensions.w, &window_dimensions.h);

    // Calculer la position de destination
    SDL_Rect dest = {
        .x = x,
        .y = y + (int)player_y,
        .w = (int)(source.w * zoom),
        .h = (int)(source.h * zoom)
    };

    SDL_RenderCopy(renderer, sheet->texture, &source, &dest);
}

void afficher_texte_sprite(SDL_Renderer* renderer, TTF_Font* font, const char* texte, SDL_Color color, int sprite_x, int sprite_y, float sprite_zoom, int sprite_size) {
    SDL_Color contour = {0, 0, 0, 255};
    if (color.r == 213 && color.g == 126 && color.b == 45) {
        contour = (SDL_Color){247, 202, 120, 255}; // Blanc pour le contour
    }

    SDL_Surface* text_surface = TTF_RenderUTF8_Blended(font, texte, color);
    if (!text_surface) return;
    SDL_Texture* text_texture = SDL_CreateTextureFromSurface(renderer, text_surface);

    SDL_Surface* contour_surface = TTF_RenderUTF8_Blended(font, texte, contour);
    SDL_Texture* contour_texture = SDL_CreateTextureFromSurface(renderer, contour_surface);

    int text_w, text_h;
    SDL_QueryTexture(text_texture, NULL, NULL, &text_w, &text_h);

    SDL_Rect text_rect = {
        .x = sprite_x + ((int)(sprite_size * sprite_zoom) - text_w) / 2,
        .y = sprite_y - text_h - 20,
        .w = text_w,
        .h = text_h
    };

    // Contour plus fin (4 directions)
    for (int dx = -2; dx <= 2; dx++) {
    for (int dy = -2; dy <= 2; dy++) {
        if (dx == 0 && dy == 0) continue; // Ne pas dessiner sur le texte lui-même
        SDL_Rect r = text_rect;
        r.x += dx;
        r.y += dy;
        SDL_RenderCopy(renderer, contour_texture, NULL, &r);
    }
}

    SDL_RenderCopy(renderer, text_texture, NULL, &text_rect);

    SDL_FreeSurface(text_surface);
    SDL_DestroyTexture(text_texture);
    SDL_FreeSurface(contour_surface);
    SDL_DestroyTexture(contour_texture);
}

void afficher_choix_niveau(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on) {
    
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150); // 180 = opacité (~70%)
    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    SDL_Rect overlay = {0, 0, w, h};
    SDL_RenderFillRect(renderer, &overlay);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    affichage_boutons(renderer, boutons, nb_boutons);
    if (son_on)
        affichage_boutons(renderer, bouton_son_on, 1);
    else
        affichage_boutons(renderer, bouton_son_off, 1);
}

void afficher_choix_carte(SDL_Renderer* renderer, Bouton* boutons, int nb_boutons, Bouton* bouton_son_on, Bouton* bouton_son_off, int son_on) {
    
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 150); // 180 = opacité (~70%)
    int w, h;
    SDL_GetRendererOutputSize(renderer, &w, &h);
    SDL_Rect overlay = {0, 0, w, h};
    SDL_RenderFillRect(renderer, &overlay);
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);

    affichage_boutons(renderer, boutons, nb_boutons);
    if (son_on)
        affichage_boutons(renderer, bouton_son_on, 1);
    else
        affichage_boutons(renderer, bouton_son_off, 1);
}

int exec_menu(){
Uint32 last_time = SDL_GetTicks();
    // SDL_setenv("SDL_VIDEODRIVER", "x11", 1);
    float sprite_zoom = 1.0f;

    if (TTF_Init() == -1) {
    printf("Erreur d'initialisation de SDL_ttf : %s\n", TTF_GetError());
        return 1;
    }
    TTF_Font* font = ouvrir_police_adaptee("./assets/Polices/rubik/Rubik-Bold.ttf", sprite_zoom, 10); // Mets le chemin de ta police
    if (!font) {
        printf("Erreur chargement police : %s\n", TTF_GetError());
        return 1;
    }
    TTF_Font* font_2 = ouvrir_police_adaptee("./assets/Polices/ARCADECLASSIC.TTF", sprite_zoom, 16); // Mets le chemin de ta police
    if (!font_2) {
        printf("Erreur chargement police : %s\n", TTF_GetError());
        return 1;
    }
    SDL_Init(SDL_INIT_VIDEO);
    if (Mix_OpenAudio(44100, MIX_DEFAULT_FORMAT, 2, 2048) < 0) {
        printf("Erreur d'initialisation de SDL_mixer : %s\n", Mix_GetError());
        return 1;
    }
    

    SDL_Window* window = SDL_CreateWindow("Maze of Gold", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1600, 1000, SDL_WINDOW_SHOWN);   
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC); // Ajout VSYNC

    Mix_Music* musique = Mix_LoadMUS("./musics/summer nights.ogg");
    if (!musique) {
        printf("Erreur chargement musique : %s\n", Mix_GetError());
    }
    if (musique) {
        Mix_PlayMusic(musique, -1);
    }

    Mix_Chunk* son_clic = Mix_LoadWAV("./sounds/select.wav");
    if (!son_clic) {
        printf("Erreur chargement son clic : %s\n", Mix_GetError());
    }

    Mix_Chunk* son_confirm = Mix_LoadWAV("./sounds/Confirm 1.wav");
    if (!son_clic) {
        printf("Erreur chargement son clic : %s\n", Mix_GetError());
    }

    Mix_Chunk* son_erreur = Mix_LoadWAV("./sounds/Cancel 1.wav");
    if (!son_erreur) {
        printf("Erreur chargement son erreur : %s\n", Mix_GetError());
    }

    // ECRAN ACCUEIL

    int window_w, window_h;
    SDL_GetWindowSize(window, &window_w, &window_h);
    float scale;
    // * PARALLAXE *
    SDL_Texture* bg_texture[NB_BACKGROUND];
    bg_texture[0] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/1.png", window, renderer);
    bg_texture[1] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/2.png", window, renderer);
    bg_texture[2] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/3.png", window, renderer);
    bg_texture[3] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/4.png", window, renderer);
    bg_texture[4] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/5.png", window, renderer);
    bg_texture[5] = load_texture_from_image("./assets/mountains/parallaxe/MountainsLayers/6.png", window, renderer);


    int direction = 1;
    float offsets[NB_BACKGROUND] = {0};
    float speeds[NB_BACKGROUND] = {0, 0.6, 1, 1.8, 2.4, 5};


    // * TITRE DU JEU *
    SDL_Texture* logo = load_texture_from_image("./assets/logo.png", window, renderer);
    int w_mc, h_mc;
    SDL_QueryTexture(logo, NULL, NULL, &w_mc, &h_mc);
    int offset_x = (window_w - w_mc * scale) / 2;
    int offset_y = (window_h - h_mc * scale) / 2;


    // LES 3 THEMES DE LABYRINTHE
    SDL_Texture* labyrinthes[NB_LABYRINTHES];

    labyrinthes[0] = load_texture_from_image("./assets/img_lab_originale.png", window, renderer);
    labyrinthes[1] = load_texture_from_image("./assets/img_lab_rouge.png", window, renderer);
    labyrinthes[2] = load_texture_from_image("./assets/img_lab_bleu.png", window, renderer);
    int w_lab, h_lab;
    SDL_QueryTexture(labyrinthes[0], NULL, NULL, &w_lab, &h_lab);
    int lab_offset_x = (window_w - w_lab * scale) / 2;
    int lab_offset_y = (window_h - h_lab * scale) / 2;
    float scale_lab;


    // * LES BOUTONS *
    Bouton boutons_menu[NB_BOUTONS_MENU];
    Bouton boutons_persos[NB_BOUTONS_PERSOS];
    Bouton boutons_niveaux[NB_BOUTONS_NIVEAUX];
    Bouton boutons_map[NB_BOUTONS_MAP];


    boutons_menu[0] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Rect/PlayText/Default.png",
        "./assets/Boutons/png@4x/Buttons/Rect/PlayText/Hover.png",
        "Play",
        0, 0, 640, 332,
        renderer,
        window
    );

    boutons_persos[0] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Square/ArrowLeft-Thin/Default.png",
        "./assets/Boutons/png@4x/Buttons/Square/ArrowLeft-Thin/Hover.png",
        "Flèche gauche",
        0, 0, 320, 332,
        renderer,
        window
    );

    boutons_persos[1] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Square/ArrowRight-Thin/Default.png",
        "./assets/Boutons/png@4x/Buttons/Square/ArrowRight-Thin/Hover.png",
        "Flèche droite",
        400, 0, 320, 332,
        renderer,
        window
    );

    boutons_persos[2] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Square/Home/Default.png",
        "./assets/Boutons/png@4x/Buttons/Square/Home/Hover.png",
        "Home",
        0, 0, 320, 332,
        renderer,
        window
);

    boutons_persos[3] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Rect/OKText/Default.png",
        "./assets/Boutons/png@4x/Buttons/Rect/OKText/Hover.png",
        "OK",
        0, 0, 640, 332,
        renderer,
        window
    );

    boutons_niveaux[0] = boutons_persos[0]; // Flèche gauche
    boutons_niveaux[1] = boutons_persos[1]; // Flèche droite
    boutons_niveaux[2] = boutons_persos[2]; // Home
    boutons_niveaux[3] = boutons_persos[3]; // OK

    boutons_map[0] = boutons_persos[0]; // Flèche gauche
    boutons_map[1] = boutons_persos[1]; // Flèche droite
    boutons_map[2] = boutons_persos[2]; // Home
    boutons_map[3] = creer_bouton_menu(
        "./assets/Boutons/png@4x/Buttons/Rect/PlayIcon/Default.png",
        "./assets/Boutons/png@4x/Buttons/Rect/PlayIcon/Hover.png",
        "Start",
        0, 0, 640, 332,
        renderer,
        window
    );



    Bouton bouton_son_off = creer_bouton_menu(
        "./assets/Boutons/png/Buttons/Square/SoundOff/Default.png",
        "./assets/Boutons/png/Buttons/Square/SoundOff/Hover.png",
        "Son",
        (window_w)/7-200, window_h*1.69, 80, 83,
        renderer,
        window
    );

    Bouton bouton_son_on = creer_bouton_menu(
        "./assets/Boutons/png/Buttons/Square/SoundOn/Default.png",
        "./assets/Boutons/png/Buttons/Square/SoundOn/Hover.png",
        "Son",
        (window_w)/7-200, window_h*1.69, 80, 83,
        renderer,
        window
    );
    
    // * ACTUALISATION DES BOUTONS & POSITIONS *
    int minotaure_x, minotaure_y;
    



    update_layout(window_w, window_h, w_mc, h_mc, w_lab, h_lab, &lab_offset_x, &lab_offset_y, &scale, &scale_lab, &offset_x, &offset_y,
              boutons_menu, boutons_persos, boutons_niveaux, boutons_map, &bouton_son_on, &bouton_son_off,
              &minotaure_x, &minotaure_y, &sprite_zoom);
    if (font) TTF_CloseFont(font);
                    font = ouvrir_police_adaptee("./assets/Polices/rubik/Rubik-Bold.ttf", sprite_zoom, 10);
                    if (font_2) TTF_CloseFont(font_2);
                    font_2 = ouvrir_police_adaptee("./assets/Polices/ARCADECLASSIC.TTF", sprite_zoom, 16);

    // * SPRITES ANIMES *
    Spritesheet sheet = {0};
    AnimationState anim = {0};

    // Initialisation du sprite courant (important !)
    sheet.texture = load_texture_from_image(sprites_paths[perso_courant], window, renderer);
    generate_spritesheet_(&sheet, 4, 5); // adapte les valeurs si besoin
    int idle_frames[] = {0, 1, 2, 3};
    set_animation(&sheet, &anim, sprites_paths[perso_courant], 4, 5, idle_frames, 4, window, renderer, "idle");


    // NIVEAUX

    // ECRAN APRES BOUTON PLAY
    // MEME FOND EN PARALLAXE


    int can_toggle_fullscreen = 1; 
    int is_fullscreen = 0;
    bool running = true;
    int quitter = 0;
    SDL_Event e;
    
    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT){
                running = false;
                quitter = 1;
            }
            switch (e.type) {
                case SDL_KEYDOWN:
                    if (e.key.keysym.sym == SDLK_ESCAPE) {
                        running = false;
                        quitter = 1;
                    } else if (e.key.keysym.sym == SDLK_F11 && can_toggle_fullscreen) {
                        is_fullscreen = !is_fullscreen;
                        if (is_fullscreen) {
                            SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
                        } else {
                            SDL_SetWindowFullscreen(window, 0);
                            SDL_SetWindowMinimumSize(window, 400, 300);
                        }
                        SDL_GetWindowSize(window, &window_w, &window_h);
                        offset_x = (window_w - w_mc * scale) / 2;
                        offset_y = (window_h - h_mc * scale) / 2;
                        can_toggle_fullscreen = 0;
                        update_layout(window_w, window_h, w_mc, h_mc, w_lab, h_lab, &lab_offset_x, &lab_offset_y, &scale, &scale_lab, &offset_x, &offset_y,
                        boutons_menu, boutons_persos, boutons_niveaux, boutons_map, &bouton_son_on, &bouton_son_off,
                        &minotaure_x, &minotaure_y, &sprite_zoom);
                        if (font) TTF_CloseFont(font);
                            font = ouvrir_police_adaptee("./assets/Polices/rubik/Rubik-Bold.ttf", sprite_zoom, 10);
                        if (font_2) TTF_CloseFont(font_2);
                            font_2 = ouvrir_police_adaptee("./assets/Polices/ARCADECLASSIC.TTF", sprite_zoom, 16);

                    }
                    break;
                case SDL_KEYUP:
                    if (e.key.keysym.sym == SDLK_F11) {
                        update_layout(window_w, window_h, w_mc, h_mc, w_lab, h_lab, &lab_offset_x, &lab_offset_y, &scale, &scale_lab, &offset_x, &offset_y,
                        boutons_menu, boutons_persos, boutons_niveaux, boutons_map, &bouton_son_on, &bouton_son_off,
                        &minotaure_x, &minotaure_y, &sprite_zoom);
                        can_toggle_fullscreen = 1;
                    }
                    break;
            }
            if (son_on)
                interactions_boutons_menu(&bouton_son_on, 1, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
            else
                interactions_boutons_menu(&bouton_son_off, 1, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
            if (etat_ecran == 0) {
                interactions_boutons_menu(boutons_menu, NB_BOUTONS_MENU, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
    }       else if (etat_ecran == 1) {
                interactions_boutons_menu(boutons_persos, NB_BOUTONS_PERSOS, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
    }   
            else if (etat_ecran == 2) {
                interactions_boutons_menu(boutons_niveaux, NB_BOUTONS_NIVEAUX, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
    }       else if (etat_ecran == 3) {
                interactions_boutons_menu(boutons_map, NB_BOUTONS_MAP, &e, &etat_ecran, &perso_courant, &niveau_courant, &map_courante, son_clic, son_confirm, son_erreur);
    }       else if (etat_ecran == 4) {
                running = false; // Quitte la boucle
    }
        }
        
        // Gestion de l'animation, parallaxe et sprites
        Uint32 current_time = SDL_GetTicks();
        float delta = (current_time - last_time) / 1000.0f;
        last_time = current_time;

        if (current_time - anim.last_time > (Uint32)anim.frame_delay) {
            anim.current_frame = (anim.current_frame + 1) % anim.nb_frames;  
            anim.last_time = current_time;
        }
        
        for (int i = 0; i < NB_BACKGROUND; i++)
            offsets[i] += direction * speeds[i] * delta * 60;

        SDL_RenderClear(renderer);

        render_background_parallax(bg_texture, offsets, window, renderer);
        SDL_Color color = {255, 255, 255, 255}; // Blanc
        SDL_Color color_2 = {213, 126, 45, 255}; // Orange


        
        if (etat_ecran == 0) {
            afficher_menu(renderer, boutons_menu, NB_BOUTONS_MENU, &bouton_son_on, &bouton_son_off, son_on);
            afficher_texture_adaptee(renderer, logo, offset_y, offset_x, scale);
        } else if (etat_ecran == 1) {
            afficher_persos(renderer, boutons_persos, NB_BOUTONS_PERSOS, &bouton_son_on, &bouton_son_off, son_on);
            afficher_texte_sprite(renderer, font_2, "Choix du personnage", color_2, 0, window_h * 0.15, 1.0f, window_w);
            afficher_texte_sprite(renderer, font, sprites_noms[perso_courant], color, minotaure_x, minotaure_y, sprite_zoom, 32);
            
            // * Gestion de l'affichage du bon sprite * //
            static int last_perso = -1;
            if (last_perso != perso_courant) {
                if (sheet.texture) SDL_DestroyTexture(sheet.texture);
                sheet.texture = load_texture_from_image(sprites_paths[perso_courant], window, renderer);
                generate_spritesheet_(&sheet, 4, 5); // adapte si besoin
                int idle_frames[] = {0, 1, 2, 3};
                set_animation(&sheet, &anim, (char*)sprites_paths[perso_courant], 4, 5, idle_frames, 4, window, renderer, "idle");
                last_perso = perso_courant;
            }

            animate(&sheet, &anim, window, renderer, sprite_zoom, 0, minotaure_x, minotaure_y);
        } else if (etat_ecran == 2) {
            // Titre "Choix de la difficulté"
            afficher_choix_niveau(renderer, boutons_niveaux, NB_BOUTONS_NIVEAUX, &bouton_son_on, &bouton_son_off, son_on);

            afficher_texte_sprite(renderer, font_2, "Choix  de  la  difficulte", color_2, 0, window_h * 0.15, 1.0f, window_w);

            afficher_texte_sprite(renderer, font, niveaux_noms[niveau_courant], color, minotaure_x, window_h/2, sprite_zoom, 32);
        } else if (etat_ecran == 3) {
            // Titre "Choix de la map"
            afficher_choix_carte(renderer, boutons_map, NB_BOUTONS_MAP, &bouton_son_on, &bouton_son_off, son_on);
            afficher_texte_sprite(renderer, font_2, "Choix  de  la  carte", color_2, 0, window_h * 0.11, 1.0f, window_w);
            afficher_texte_sprite(renderer, font, map_noms[map_courante], color, minotaure_x, window_h/1.514, sprite_zoom, 32);
            afficher_texture_adaptee(renderer, labyrinthes[map_courante], lab_offset_y, lab_offset_x, scale);
            // Ici tu peux mettre le code pour l'écran de jeu
            // animate(&sheet, &anim, window, renderer, sprite_zoom, 0, minotaure_x, minotaure_y);
        }

        
        SDL_RenderPresent(renderer);
    }

    TTF_CloseFont(font);
    TTF_CloseFont(font_2);
    TTF_Quit();
    Mix_FreeMusic(musique);
    Mix_CloseAudio();
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return !quitter;
}
