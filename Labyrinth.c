#include <stdio.h>
#include <stdlib.h>
#include <limits.h>
#include <time.h>
#include <math.h>
#include "sdd.h"
#include "Labyrinth.h"


int WIDTH_LAB;
int HEIGHT_LAB;
int NB_NOEUD;
int MAX_ARETES;
int CELL_SIZE;
int WINDOW_WIDTH;
int WINDOW_HEIGHT;

void swap(int x, int y){
    int temp = x;
    x = y;
    y = temp;
}

void fisher_yates(Arete * aretes, int n) {
    for (int i = n - 1; i > 0; i--) {
        int j = rand() % (i + 1);
        Arete tmp = aretes[i];
        aretes[i] = aretes[j];
        aretes[j] = tmp;
    }
}

void kruskal(Graphe* g, Arete* resultat, int* nb_resultat) {
    *nb_resultat = 0;

    Partition* p = creer(g->nb_noeuds);

    Arete *melange = malloc(NB_NOEUD * sizeof(Arete));
    for (int i = 0; i < g->nb_aretes; i++) {
        melange[i] = g->aretes[i];
    }

    fisher_yates(melange, g->nb_aretes);
    for (int i = 0; i < g->nb_aretes && *nb_resultat < g->nb_noeuds - 1; i++) {
        int u = melange[i].u;
        int v = melange[i].v;
        if (recuperer_classe(p, u) != recuperer_classe(p, v)) {
            resultat[*nb_resultat] = melange[i];
            (*nb_resultat)++;
            fusion(p, u, v);
        }
    }
    g->nb_aretes=*nb_resultat;
    liberer(p);
    free(melange);
}

void kruskal_avec_cycles(Graphe* g, Arete* resultat, int* nb_resultat) {
    *nb_resultat = 0;
    Partition* p = creer(g->nb_noeuds);

    Arete *melange = malloc(MAX_ARETES * sizeof(Arete));
    for (int i = 0; i < g->nb_aretes; i++) melange[i] = g->aretes[i];
    fisher_yates(melange, g->nb_aretes);

    for (int i = 0; i < g->nb_aretes; i++) {
        int u = melange[i].u;
        int v = melange[i].v;
        if (recuperer_classe(p, u) != recuperer_classe(p, v)) {
           
                resultat[*nb_resultat] = melange[i];
                (*nb_resultat)++;
               
                fusion(p, u, v);
            
        } else {
            double r = (double)rand() / RAND_MAX;
            if (r < PORBA_KRUSKAL ) {
                resultat[*nb_resultat] = melange[i];
                (*nb_resultat)++;
               
                
                fusion(p, u, v);
            }
        }
    }
    g->nb_aretes = *nb_resultat;
    liberer(p);
    free(melange);
}

void creer_tab_score(Graphe *g, int* score){
    for(int i=0; i < NB_NOEUD; i++){
        score[i] = 15;
    }
    for(int i=0; i < g->nb_aretes; i++){
        Arete a = g->aretes[i];
        if(a.u + 1 == a.v){
            if(score[a.u] >= 4) score[a.u] -= 4;
            if(score[a.v] >= 1) score[a.v] -= 1; 
        } else {
            if(score[a.u] >= 8) score[a.u] -= 8; 
            if(score[a.v] >= 2) score[a.v] -= 2; 
        }
    }
}




// Initialisation : chaque élément est sa propre racine
Partition* creer(int n) {
    Partition *p = malloc(sizeof(Partition));
    p->taille = n;
    p->parent = malloc(n * sizeof(int));
    p->hauteur = malloc(n * sizeof(int));
    for (int i = 0; i < n; i++) {
        p->parent[i] = i;
        p->hauteur[i] = 0;
    }
    return p;
}

// Recherche avec compression de chemin
int recuperer_classe(Partition *p, int x) {
    if (p->parent[x] != x)
        p->parent[x] = recuperer_classe(p, p->parent[x]); // compression
    return p->parent[x];
}

// Fusion avec union par hauteur
void fusion(Partition *p, int x, int y) {
    int racine_x = recuperer_classe(p, x);
    int racine_y = recuperer_classe(p, y);

    if (racine_x == racine_y) return; // déjà dans la même classe

    if (p->hauteur[racine_x] > p->hauteur[racine_y]) {
        p->parent[racine_y] = racine_x;
    } else if (p->hauteur[racine_x] < p->hauteur[racine_y]) {
        p->parent[racine_x] = racine_y;
    } else {
        p->parent[racine_y] = racine_x;
        p->hauteur[racine_x]++;
    }
}

// Affichage des classes (naïf, sans structure optimisée)
void lister_partition(Partition *p) {
    printf("Partition :\n");
    for (int i = 0; i < p->taille; i++) {
        int racine = recuperer_classe(p, i);
        printf("Élément %d -> classe %d\n", i, racine);
    }
}

// Libération mémoire
void liberer(Partition *p) {
    free(p->parent);
    free(p->hauteur);
    free(p);
}

// ===========================
// Application : composantes connexes d’un graphe
// ===========================

// Graphe non orienté représenté par liste d’arêtes

// Calcul des composantes connexes
int composantes_connexes(int nb_sommets, Arete *aretes, int nb_aretes, int *composantes) {
    Partition *p = creer(nb_sommets);

    for (int i = 0; i < nb_aretes; i++) {
        fusion(p, aretes[i].u, aretes[i].v);
    }

    // Remplir le tableau des composantes
    for (int i = 0; i < nb_sommets; i++) {
        composantes[i] = recuperer_classe(p, i);
    }

    // Compter le nombre de classes différentes
    int nb_comp = 0;
    int *vu = calloc(nb_sommets, sizeof(int));
    for (int i = 0; i < nb_sommets; i++) {
        int racine = composantes[i];
        if (!vu[racine]) {
            vu[racine] = 1;
            nb_comp++;
        }
    }

    free(vu);
    liberer(p);
    return nb_comp;
}

void creer_matrice(int **matrice, Arete * aretes, int nb_aretes) {
    for(int i = 0; i < NB_NOEUD; i++){
        for(int j = 0; j < NB_NOEUD; j++){
            matrice[i][j] = 0;
        }
    }

    for (int i = 0; i < nb_aretes; i++) {
        int u = aretes[i].u;
        int v = aretes[i].v;
        matrice[u][v] = 1;
        matrice[v][u] = 1;
    }
}

void afficherMatrice(int **matrice) {
    for (int i = 0; i < NB_NOEUD; i++) {
        for (int j = 0; j < NB_NOEUD; j++) {
            printf("%d ", matrice[i][j]);
        }
        printf("\n");
    }
}

void exporter_graphviz(int **matrice, const char *nom_fichier) {
    FILE *f = fopen(nom_fichier, "w");

    fprintf(f, "graph G {\n");

    for (int i = 0; i < NB_NOEUD; i++) {
        fprintf(f, "    %d;\n", i);
    }

    for (int i = 0; i < NB_NOEUD; i++) {
        for (int j = i + 1; j < NB_NOEUD; j++) {
            if (matrice[i][j]) {
                fprintf(f, "    %d -- %d;\n", i, j);
            }
        }
    }

    fprintf(f, "}\n");
    fclose(f);
}

void exporter_graphviz_clusters(int **matrice, int *composantes, const char *nom_fichier) {
    // Associer chaque racine à un numéro de cluster
    int *racines = malloc(NB_NOEUD * sizeof(int)), *cluster_id = malloc(NB_NOEUD * sizeof(int)), idx = 0;
    for (int i = 0; i < NB_NOEUD; i++) cluster_id[i] = -1;
    for (int i = 0; i < NB_NOEUD; i++) {
        int racine = composantes[i];
        int found = 0;
        for (int j = 0; j < idx; j++) {
            if (racines[j] == racine) {
                found = 1;
                break;
            }
        }
        if (!found) {
            racines[idx++] = racine;
        }
    }
    // Associer chaque racine à un numéro de cluster
    for (int i = 0; i < idx; i++) {
        cluster_id[racines[i]] = i;
    }

    FILE *f = fopen(nom_fichier, "w");
    if (!f) {
        perror("Erreur ouverture fichier");
        return;
    }

    fprintf(f, "graph G {\n");

    // Clusters pour chaque composante
    for (int c = 0; c < idx; c++) {
        fprintf(f, "  subgraph cluster_%d {\n", c);
        fprintf(f, "    label = \"Composante %d\";\n", c);
        for (int i = 0; i < NB_NOEUD; i++) {
            if (cluster_id[composantes[i]] == c)
                fprintf(f, "    %d;\n", i);
        }
        fprintf(f, "  }\n");
    }

    // Arêtes
    for (int i = 0; i < NB_NOEUD; i++) {
        for (int j = i + 1; j < NB_NOEUD; j++) {
            if (matrice[i][j]) {
                fprintf(f, "  %d -- %d;\n", i, j);
            }
        }
    }

    fprintf(f, "}\n");
    fclose(f);
    free(racines);
    free(cluster_id);
}

void creer_graphe(Graphe *g, int n) {
    g->nb_noeuds = n;
    g->nb_aretes = 0;
    g->aretes = malloc(MAX_ARETES * sizeof(Arete));
    for (int i = 0; i < n; i++) {
        for (int j = i+1; j < n; j++) {
            if (rand() % PROBA == 0) {
                g->aretes[g->nb_aretes].u = i;
                g->aretes[g->nb_aretes].v = j;
                g->aretes[g->nb_aretes].poids = 1; // poids aléatoire entre 1 et 10
                g->nb_aretes++;
            }
        }
    }
}

void afficher_graphe(Graphe *g) {
    printf("Graphe avec %d noeuds et %d aretes :\n", g->nb_noeuds, g->nb_aretes);
    for (int i = 0; i < g->nb_aretes; i++) {
        printf("%d -- %d\n", g->aretes[i].u, g->aretes[i].v);
    }
}

void creer_graphe_labyrinth(Graphe *g) {
    g->nb_noeuds = NB_NOEUD;
    g->nb_aretes = 0;
    g->aretes = malloc(MAX_ARETES * sizeof(Arete));
    for (int i = 0; i < HEIGHT_LAB; i++) {
        for (int j = 0; j < WIDTH_LAB; j++) {
            int u = i * WIDTH_LAB + j;
            if(j+1 < WIDTH_LAB) {
                g->aretes[g->nb_aretes].u = u;
                g->aretes[g->nb_aretes].v = u + 1;
                g->aretes[g->nb_aretes].poids =  1; // poids aléatoire entre 1 et 10
                g->nb_aretes++;
            }
            if(i+1 < HEIGHT_LAB) {
                g->aretes[g->nb_aretes].u = u;
                g->aretes[g->nb_aretes].v = u + WIDTH_LAB;
                g->aretes[g->nb_aretes].poids = 1; // poids aléatoire entre 1 et 10
                g->nb_aretes++;
            }
        }
    }
}

float min(float a, float b){
    if(a>b){
        return b;
    }
    return a;
}

void init_lab_dimensions(int width_w, int height_w, int width, int height) {
    WINDOW_WIDTH = width_w;
    WINDOW_HEIGHT = height_w;
    WIDTH_LAB = width;
    HEIGHT_LAB = height;
    NB_NOEUD = WIDTH_LAB * HEIGHT_LAB;
    MAX_ARETES = (WIDTH_LAB-1) * HEIGHT_LAB + (HEIGHT_LAB-1) * WIDTH_LAB;
    CELL_SIZE = (int)min(WINDOW_WIDTH / WIDTH_LAB, WINDOW_HEIGHT / HEIGHT_LAB);
    
}

