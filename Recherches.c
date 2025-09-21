#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <math.h>
#include "sdd.h"
#include "Labyrinth.h"
#include "Recherches.h"

void afficher_labyrinthe(int* score, int position, int destination) {
    for (int i = 0; i < HEIGHT_LAB; i++) {
        for (int j = 0; j < WIDTH_LAB; j++) {
            int idx = i * WIDTH_LAB + j;
            if (idx == position) printf("@ ");
            else if (idx == destination) printf("X ");
            else if ((score[idx] & 15) != 15) printf(". ");
            else printf("? ");
        }
        printf("\n");
    }
    printf("\n");
}

int sont_voisins(int a, int b, int* score) {
    int xa = a % WIDTH_LAB, ya = a / WIDTH_LAB;
    int xb = b % WIDTH_LAB, yb = b / WIDTH_LAB;

    if (abs(xa - xb) + abs(ya - yb) != 1) return 0;

    if (xa == xb) {
        if (ya < yb)
            return !(score[a] & 8) && !(score[b] & 2); // bas et haut
        else
            return !(score[a] & 2) && !(score[b] & 8);
    } else {
        if (xa < xb)
            return !(score[a] & 4) && !(score[b] & 1); // droite et gauche
        else
            return !(score[a] & 1) && !(score[b] & 4);
    }
}

int voisins_accessibles(int noeud, int* score, int* voisins) {
    int x = noeud % WIDTH_LAB, y = noeud / WIDTH_LAB;
    int dx[4] = {1, -1, 0, 0}, dy[4] = {0, 0, 1, -1};
    int n = 0;

    for (int d = 0; d < 4; d++) {
        int nx = x + dx[d], ny = y + dy[d];
        if (nx < 0 || ny < 0 || nx >= WIDTH_LAB || ny >= HEIGHT_LAB) continue;
        int v = ny * WIDTH_LAB + nx;
        if (sont_voisins(noeud, v, score)) {
            voisins[n++] = v;
        }
    }

    return n;
}

S* BFS_score(int origine, int taille, int* score) {
    S* resultat = malloc(sizeof(S));
    resultat->distance = malloc(taille * sizeof(int));
    resultat->visites = malloc(taille * sizeof(int));
    resultat->taille = taille;

    for (int i = 0; i < taille; i++) {
        resultat->distance[i] = -1;
        resultat->visites[i] = 0;
    }

    File* file = creer_file(taille);
    enfiler(file, origine);
    resultat->distance[origine] = 0;
    resultat->visites[origine] = 1;

    while (!est_vide_file(file)) {
        int courant;
        defiler(file, &courant);
        int voisins[4];
        int n = voisins_accessibles(courant, score, voisins);
        for (int i = 0; i < n; i++) {
            int v = voisins[i];
            if (!resultat->visites[v]) {
                resultat->distance[v] = resultat->distance[courant] + 1;
                resultat->visites[v] = 1;
                enfiler(file, v);
            }
        }
    }

    detruire_file(file);
    return resultat;
}




void afficher_resultat(S* resultat, int taille) {
    printf("Visites: ");
    for (int i = 0; i < taille; i++) {
        printf("%d ", resultat->visites[i]);
    }
    printf("\nDistances: ");
    for (int i = 0; i < taille; i++) {
        printf("%d ", resultat->distance[i]);
    }
    printf("\n");
}

void detruire_resultat(S* resultat) {
    free(resultat->visites);
    free(resultat->distance);
    free(resultat);
}







void exploration_adaptative(int* score, int origine, int destination, int * chemin, int * nb_noeuds) {
    int* connaissance = calloc(NB_NOEUD, sizeof(int));
    int position = origine;
    int precedent = -1; // on garde en mémoire la case précédente

    S* estimation = BFS_score(destination, NB_NOEUD, connaissance);

    while (position != destination) {
        int a_transite = 0;

        while (!a_transite) {
            int voisins[4];
            int n = voisins_accessibles(position, score, voisins);
            int suivant = -1, min_dist = INT_MAX;

            for (int i = 0; i < n; i++) {
                int v = voisins[i];
                if (v == precedent) continue; // éviter d'osciller
                if (estimation->distance[v] >= 0 && estimation->distance[v] < min_dist) {
                    min_dist = estimation->distance[v];
                    suivant = v;
                }
            }

            // Si on n’a rien trouvé d’autre que le précédent, on l’autorise (dernière chance)
            if (suivant == -1 && n > 0) {
                for (int i = 0; i < n; i++) {
                    int v = voisins[i];
                    if (estimation->distance[v] >= 0 && estimation->distance[v] < min_dist) {
                        min_dist = estimation->distance[v];
                        suivant = v;
                        
                    }
                }
            }

            if (suivant == -1) {
                printf("Bloqué : aucun voisin atteignable.\n");
                free(estimation->distance);
                free(estimation->visites);
                free(estimation);
                free(connaissance);
                return;
            }

            if (sont_voisins(position, suivant, score)) {
                connaissance[position] = score[position];
                connaissance[suivant] = score[suivant];
                precedent = position; // on se souvient d'où on vient
                position = suivant;
                chemin[(*nb_noeuds)++] = suivant;
                free(estimation->distance);
                free(estimation->visites);
                free(estimation);
                estimation = BFS_score(destination, NB_NOEUD, connaissance);
                a_transite = 1;
            } else {
                // mise à jour du mur
                int diff = suivant - position;
                if (diff == 1) {
                    connaissance[position] = 4;
                    connaissance[suivant] = 1;
                } else if (diff == -1) {
                    connaissance[position] = 1;
                    connaissance[suivant] = 4;
                } else if (diff == WIDTH_LAB) {
                    connaissance[position] = 8;
                    connaissance[suivant] = 2;
                } else if (diff == -WIDTH_LAB) {
                    connaissance[position] = 2;
                    connaissance[suivant] = 8;
                }
                free(estimation->distance);
                free(estimation->visites);
                free(estimation);
                estimation = BFS_score(destination, NB_NOEUD, connaissance);
                
            }

            afficher_labyrinthe(score, position, destination);
        }
    }

    printf("Destination atteinte !\n");
    free(estimation->distance);
    free(estimation->visites);
    free(estimation);
    free(connaissance);
}

void afficher_labyrinthe_connu1_score(int* score, Node* F, Node* O, int destination, int position_bonhomme) {
    // Calculer les coordonnées (x_bonhomme, y_bonhomme) à partir de la position
    int x_bonhomme = position_bonhomme % WIDTH_LAB;
    int y_bonhomme = position_bonhomme / WIDTH_LAB;

    for (int i = 0; i < HEIGHT_LAB; i++) {
        for (int j = 0; j < WIDTH_LAB; j++) {
            int idx = i * WIDTH_LAB + j;
            char ch = '?';  // Par défaut, la case est inconnue

            // Si on est sur la destination, on affiche 'X'
            if (idx == destination) {
                ch = 'X'; // Destination
            }
            // Si le bonhomme est sur cette case, on affiche '@'
            else if (x_bonhomme == j && y_bonhomme == i) {
                ch = '@'; // Bonhomme
            }
            // Si la case a été visitée, on affiche 'V'
            else if (search(F, idx)) {
                ch = 'V'; // Visité
            }
            // Si la case a été découverte mais pas encore visitée, on affiche 'o'
            else if (search(O, idx)) {
                ch = 'o'; // Découvert mais pas encore visité
            }
            // Si la case a une issue connue (au moins un mur ouvert), on affiche '.'
            else if ((score[idx] & 15) != 15) {
                ch = '.'; // Au moins une issue connue
            }

            // Affichage de la case avec le caractère approprié
            printf("%c ", ch);
        }
        printf("\n");  // Nouvelle ligne après chaque ligne du labyrinthe
    }

    printf("\n");  // Nouvelle ligne après tout l'affichage du labyrinthe
}

void chemin_vers(int depart, int arrivee, int* score, Node* F, Node* O, int destination, int * chemin, int * nb_noeuds) {
    S* bfs = BFS_score(arrivee, NB_NOEUD, score); // depuis la cible vers le départ
    int courant = depart;

    while (courant != arrivee) {
        int voisins[4];
        int n = voisins_accessibles(courant, score, voisins);

        int suivant = -1, min_dist = INT_MAX;
        for (int i = 0; i < n; i++) {
            int v = voisins[i];
            if (bfs->distance[v] >= 0 && bfs->distance[v] < min_dist) {
                min_dist = bfs->distance[v];
                suivant = v;
            }
        }

        if (suivant == -1) {
            printf("Erreur : aucun chemin vers la cible.\n");
            break;
        }

        // Marquer comme visité
        F = insert(F, suivant);

        // Afficher l’état actuel avec @ qui se déplace
        afficher_labyrinthe_connu1_score(score, F, O, destination, courant);
        if (*nb_noeuds >= 10*NB_NOEUD) {
            printf("Erreur : chemin trop long, dépassement mémoire\n");
            break; // ou return
        }
        chemin[(*nb_noeuds)++] = suivant;
        
        //afficher_labyrinthe_connu1_score(score, F, O, destination, courant);
        courant = suivant;
    }

    free(bfs->distance); free(bfs->visites); free(bfs);
}


void exploration_destination_inconnue(int origine, int destination, int* score, int * chemin, int * nb_noeuds) {
    Node* F = NULL;  // Visités
    Node* O = NULL;  // Découverts
    int *labyrinthe= malloc(NB_NOEUD*sizeof(int));// Matrice pour représenter les murs
    for (int i = 0; i < NB_NOEUD; i++) {
        labyrinthe[i] = 0; // Initialiser sans tous les murs 
    }
    int noeud = origine;
    O = insert(O, noeud);
    
    while (noeud != destination) {

        // Ajouter le nœud à la liste des visités et le retirer de la liste des découverts
        F = insert(F, noeud);
        O = delete(O, noeud);
        int suivant = -1;

        int voisins[4];
        int n = voisins_accessibles(noeud, score, voisins);  // Trouver les voisins accessibles
        

        // Récupérer les coordonnées du nœud actuel
        int x = noeud % WIDTH_LAB, y = noeud / WIDTH_LAB;

        // Explorer les voisins accessibles et mettre à jour les murs dans la matrice
        for (int i = 0; i < n; i++) {
            int v = voisins[i];
            int vx = v % WIDTH_LAB, vy = v / WIDTH_LAB;

            // Si le voisin est un passage libre et qu'il n'est pas encore visité
            if (!search(F, v)) {
                if (!search(O, v)) {
                    O = insert(O, v);  // Ajouter à la liste des découverts
                }
                if (suivant == -1) suivant = v;
            }

            // Mettre à jour les murs selon la direction (utiliser les valeurs directes)
            if (vx == x + 1 && vy == y) {  // Voisin à droite
                labyrinthe[x + WIDTH_LAB * y] = 4;  // Mur à droite pour la case actuelle
                labyrinthe[vx + WIDTH_LAB * vy] = 1; // Mur à gauche pour le voisin
            } else if (vx == x - 1 && vy == y) {  // Voisin à gauche
                labyrinthe[x + WIDTH_LAB * y] = 1;  // Mur à gauche pour la case actuelle
                labyrinthe[vx + WIDTH_LAB * vy] = 4; // Mur à droite pour le voisin
            } else if (vx == x && vy == y - 1) {  // Voisin en haut
                labyrinthe[x + WIDTH_LAB * y] = 2;  // Mur en haut pour la case actuelle
                labyrinthe[vx + WIDTH_LAB * vy] = 8; // Mur en bas pour le voisin
            } else if (vx == x && vy == y + 1) {  // Voisin en bas
                labyrinthe[x + WIDTH_LAB * y] = 8;  // Mur en bas pour la case actuelle
                labyrinthe[vx + WIDTH_LAB * vy] = 2; // Mur en haut pour le voisin

            }
        }

        // Si tous les voisins sont visités, utiliser BFS pour rechercher un autre nœud à explorer
        if (suivant == -1) {
            S* bfs = BFS_score(noeud, NB_NOEUD, score);
            int min_dist = INT_MAX, cible = -1;

            for (int i = 0; i < NB_NOEUD; i++) {
                if (search(O, i) && bfs->distance[i] >= 0 && bfs->distance[i] < min_dist) {
                    min_dist = bfs->distance[i];
                    cible = i;
                }
            }

            if (cible == -1) {
                printf("Aucune case atteignable.\n");
                free(bfs->distance); free(bfs->visites);
                break;
            }

            free(bfs->distance); free(bfs->visites);
            

            chemin_vers(noeud, cible, score, F, O, destination, chemin, nb_noeuds);  // Suivre le chemin vers la cible
            noeud = cible;
            continue;
        }

        // Affichage de l'état du labyrinthe avec la mise à jour des informations

        //afficher_labyrinthe_connu1_score(labyrinthe, F, O, destination, noeud);
        //printf("\n");

        // Déplacement vers le voisin suivant
        if (*nb_noeuds >= 10*NB_NOEUD) {
            printf("Erreur : chemin trop long, dépassement mémoire\n");
            break; // ou return
        }
        chemin[(*nb_noeuds)++] = suivant;
        noeud = suivant;
    }

    printf("Destination atteinte : %d\n", noeud);
    free_tree(F);
    free_tree(O);
    free(labyrinthe);  // Libérer la mémoire de la matrice des murs
}



S* Dijkstra(int origine, int taille, TasBinaire* tas, Graphe* g) {
    S* resultat = malloc(sizeof(S));
    resultat->visites = malloc(taille * sizeof(int));
    resultat->distance = malloc(taille * sizeof(int));
    resultat->taille = taille;

    for (int i = 0; i < taille; i++) {
        resultat->visites[i] = 0;
        resultat->distance[i] = MAX;
    }

    inserer_tas(tas, (Noeud){.valeur = origine, .priorite = 0});
    resultat->distance[origine] = 0;

    while (!est_vide_tas(tas)) {
        Noeud courant = extraire_max(tas);
        int current = courant.valeur;
        int dist_current = -courant.priorite;

        if (resultat->visites[current]) continue;
        resultat->visites[current] = 1;

        for (int i = 0; i < g->nb_aretes; i++) {
            // Sens u -> v
            if (g->aretes[i].u == current && !resultat->visites[g->aretes[i].v]) {
                int v = g->aretes[i].v;
                int poids = g->aretes[i].poids;
                int alt = dist_current + poids;
                if (alt < resultat->distance[v]) {
                    resultat->distance[v] = alt;
                    inserer_tas(tas, (Noeud){.valeur = v, .priorite = -alt});
                }
            }
            // Sens v -> u (pour graphe non orienté)
            if (g->aretes[i].v == current && !resultat->visites[g->aretes[i].u]) {
                int u = g->aretes[i].u;
                int poids = g->aretes[i].poids;
                int alt = dist_current + poids;
                if (alt < resultat->distance[u]) {
                    resultat->distance[u] = alt;
                    inserer_tas(tas, (Noeud){.valeur = u, .priorite = -alt});
                }
            }
        }
    }
    return resultat;
}


Node* create_node_with_weight(int key, int weight) {
    Node* n = malloc(sizeof(Node));
    n->key = key;
    n->weight = weight;
    n->left = n->right = NULL;
    return n;
}





int distance_manhattan(int n, int but) {
    int x1 = n % WIDTH_LAB;
    int y1 = n / WIDTH_LAB;
    int x2 = but % WIDTH_LAB;
    int y2 = but / WIDTH_LAB;
    return abs(x1 - x2) + abs(y1 - y2);
}

int distance_euclidienne(int n, int but) {
    int x1 = n % WIDTH_LAB;
    int y1 = n / WIDTH_LAB;
    int x2 = but % WIDTH_LAB;
    int y2 = but / WIDTH_LAB;
    return (int)sqrt((x1 - x2) * (x1 - x2) + (y1 - y2) * (y1 - y2));
}

int distance_tchebychev(int n, int but) {
    int x1 = n % WIDTH_LAB;
    int y1 = n / WIDTH_LAB;
    int x2 = but % WIDTH_LAB;
    int y2 = but / WIDTH_LAB;
    return fmax(abs(x1 - x2), abs(y1 - y2));
}


AStarState* a_star(int origine, int but, int taille, TasBinaire* tas, Graphe* g, int (*heuristique)(int, int)) {
    AStarState* state = malloc(sizeof(AStarState));
    state->closed = malloc(taille * sizeof(int));
    state->g = malloc(taille * sizeof(int));
    state->parent = malloc(taille * sizeof(int));
    state->taille = taille;

    for (int i = 0; i < taille; i++) {
        state->closed[i] = 0;
        state->g[i] = INT_MAX; // Coût initial infini
        state->parent[i] = -1; // Pas de parent initialement
    }

    inserer_tas(tas, (Noeud){.valeur = origine, .priorite = 0});
    state->g[origine] = 0;

    while (!est_vide_tas(tas)) {
        Noeud noeud_courant = extraire_max(tas);
        int u = noeud_courant.valeur;
        
        if (state->closed[u]) continue; // Si déjà exploré, on passe
        state->closed[u] = 1; // Marquer comme exploré
        if (u == but) {
            break; // Si on atteint le but, on arrête
        }
        for (int i = 0; i < g->nb_aretes; i++) {
            if (g->aretes[i].u == u) {
                int v = g->aretes[i].v;
                int poids = g->aretes[i].poids;
                int tentative_g = state->g[u] + poids;
                if (!state->closed[v] && tentative_g < state->g[v]) {
                    state->g[v] = tentative_g;
                    state->parent[v] = u;
                    int f = tentative_g + heuristique(v, but);
                    inserer_tas(tas, (Noeud){.valeur = v, .priorite = -f});
                }
            }
            if (g->aretes[i].v == u) {
                int v = g->aretes[i].u;
                int poids = g->aretes[i].poids;
                int tentative_g = state->g[u] + poids;
                if (!state->closed[v] && tentative_g < state->g[v]) {
                    state->g[v] = tentative_g;
                    state->parent[v] = u;
                    int f = tentative_g + heuristique(v, but);
                    inserer_tas(tas, (Noeud){.valeur = v, .priorite = -f});
                }
            }
        }
    }
    return state;
}

void afficher_chemin(AStarState* state, int origine, int but) {
    if (state->parent[but] == -1) {
        printf("Aucun chemin trouvé de %d à %d\n", origine, but);
        return;
    }
    int chemin[WIDTH_LAB * HEIGHT_LAB];
    int index = 0;
    for (int v = but; v != -1; v = state->parent[v]) {
        chemin[index++] = v;
    }
    printf("Chemin de %d à %d : ", origine, but);
    for (int i = index - 1; i >= 0; i--) {
        printf("%d ", chemin[i]);
    }
    printf("\n");
}

void afficher_resultat_A_star(AStarState * resultat, int taille) {
    printf("Distances depuis l'origine :\n");
    for (int i = 0; i < taille; i++) {
        if (resultat->g[i] == INT_MAX)
            printf("Noeud %d : inaccessible\n", i);
        else
            printf("Noeud %d : %d\n", i, resultat->g[i]);
    }
}

void liberer_a_star(AStarState* state) {
    free(state->closed);
    free(state->g);
    free(state->parent);
    free(state);
}

void a_star_main(int origine, int but, Graphe* g) {
    TasBinaire tas;
    init_tas(&tas);
    
    AStarState* state = a_star(origine, but, g->nb_noeuds, &tas, g, distance_manhattan);
    
    afficher_chemin(state, origine, but);
    
    liberer_a_star(state);
}

void a_star_main_euclidienne(int origine, int but, Graphe* g) {
    TasBinaire tas;
    init_tas(&tas);
    
    AStarState* state = a_star(origine, but, g->nb_noeuds, &tas, g, distance_euclidienne);
    
    afficher_chemin(state, origine, but);
    
    liberer_a_star(state);
}

void a_star_main_tchebychev(int origine, int but, Graphe* g) {
    TasBinaire tas;
    init_tas(&tas);
    
    AStarState* state = a_star(origine, but, g->nb_noeuds, &tas, g, distance_tchebychev);
    
    afficher_chemin(state, origine, but);
    
    liberer_a_star(state);
}

void a_star_main_all(int origine, int but, Graphe* g) {
    printf("A* avec distance de Manhattan :\n");
    a_star_main(origine, but, g);
    
    printf("A* avec distance euclidienne :\n");
    a_star_main_euclidienne(origine, but, g);
    
    printf("A* avec distance de Tchebychev :\n");
    a_star_main_tchebychev(origine, but, g);
}

