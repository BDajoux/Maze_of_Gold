#ifndef LABYRINTH_H
#define LABYRINTH_H

#define PORBA_KRUSKAL 0.1


typedef struct {
    int u, v;
    int poids;
} Arete;

typedef struct {
    int nb_noeuds;
    int nb_aretes;
    Arete * aretes;
} Graphe;


extern int WIDTH_LAB;
extern int HEIGHT_LAB;
extern int NB_NOEUD;
extern int MAX_ARETES;
extern int CELL_SIZE;
extern int WINDOW_WIDTH;
extern int WINDOW_HEIGHT;

void swap(int x, int y);
void fisher_yates(Arete* aretes, int n);
void kruskal(Graphe* g, Arete* resultat, int* nb_resultat);
void kruskal_avec_cycles(Graphe* g, Arete* resultat, int* nb_resultat);
void creer_tab_score(Graphe *g, int* score);

#define PROBA 3


typedef struct {
    int *parent;
    int *hauteur;
    int taille;
} Partition;


// Partition (Union-Find)
Partition* creer(int n);
int recuperer_classe(Partition *p, int x);
void fusion(Partition *p, int x, int y);
void lister_partition(Partition *p);
void liberer(Partition *p);

// Composantes connexes
int composantes_connexes(int nb_sommets, Arete *aretes, int nb_aretes, int *composantes);

// Matrice d'adjacence
void creer_matrice(int **matrice, Arete *aretes, int nb_aretes);
void afficherMatrice(int **matrice);

// Export Graphviz
void exporter_graphviz(int **matrice, const char *nom_fichier);
void exporter_graphviz_clusters(int **matrice, int *composantes, const char *nom_fichier);

void creer_graphe(Graphe *g, int n);
void afficher_graphe(Graphe *g);
void creer_graphe_labyrinth(Graphe *g);

void init_lab_dimensions(int width_w, int height_w, int width, int height);

#endif // LABYRINTH_H   