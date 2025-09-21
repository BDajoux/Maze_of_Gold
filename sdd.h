#ifndef SDD_H
#define SDD_H

// FILE (file circulaire)
typedef struct File {
    int *elements;
    int debut;
    int fin;
    int taille;
} File;

File *creer_file(int taille);
void detruire_file(File *file);
int est_vide_file(File *file);
int est_pleine(File *file);
int enfiler(File *file, int element);
int defiler(File *file, int *element);
int premier(File *file, int *element);
void afficher_file(File *file);

// TAS BINAIRE
#define MAX_TAS 1000

typedef struct {
    int valeur;
    int priorite;
} Noeud;

typedef struct {
    Noeud tab[MAX_TAS];
    int taille;
} TasBinaire;

void init_tas(TasBinaire *tas);
void inserer_tas(TasBinaire *tas, Noeud n);
Noeud extraire_max(TasBinaire *tas);
int est_vide_tas(TasBinaire *tas);

// ARBRE BINAIRE DE RECHERCHE
typedef struct Node {
    int key;
    int weight;
    struct Node *left;
    struct Node *right;
} Node;

Node* create_node(int key);
Node* insert(Node* root, int key);
Node* search(Node* root, int key);
Node* delete(Node* root, int key);
void inorder(Node* root);
void print_tree(Node* root, int level);
void free_tree(Node* root);
int count_nodes(Node* root);

#endif // SDD_H