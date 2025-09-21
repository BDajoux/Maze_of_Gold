#ifndef DFS_H
#define DFS_H

// #define NB_NOEUD (WIDTH_LAB * HEIGHT_LAB)

#include "sdd.h"
#include "Labyrinth.h"

#define MAX 2147483647
// 0 = inconnu, -1 = mur, >0 = coût connu
typedef struct {
    int ** cout; // 4 directions : 0=droite, 1=gauche, 2=bas, 3=haut
} Connaissance;

typedef struct S {
    int* visites;
    int* distance;
    int taille;
} S;


int sont_voisins(int a, int b, int* score);
int voisins_accessibles(int noeud, int* score, int* voisins);
S* BFS_score(int origine, int taille, int* score);
void afficher_resultat(S* resultat, int taille);
void detruire_resultat(S* resultat);

S* Dijkstra(int origine, int taille, TasBinaire* tas, Graphe* g);

Node* create_node_with_weight(int key, int weight);




// Affiche le labyrinthe connu jusqu'à présent avec la position courante et la destination

void afficher_labyrinthe_connu1_score(int* score, Node* F, Node* O, int destination, int position_bonhomme);

void afficher_labyrinthe(int* score, int position, int destination);

// Lancement de l'algorithme d'exploration adaptative
void exploration_adaptative(int* score, int origine, int destination, int * chemin, int * nb_noeuds);

void chemin_vers(int depart, int arrivee, int* score, Node* F, Node* O, int destination, int * chemin, int * nb_noeuds);
void exploration_destination_inconnue(int origine, int destination, int* score, int * chemin, int * nb_noeuds);



typedef struct {
    int* closed;    // 1 si exploré (closed list), 0 sinon
    int* g;         // coût réel depuis le départ
    int* parent;    // parent[i] = noeud parent de i
    int taille;
} AStarState;

// Heuristiques
int distance_manhattan(int n, int but);
int distance_euclidienne(int n, int but);
int distance_tchebychev(int n, int but);

// Algorithme A*
AStarState* a_star(int origine, int but, int taille, TasBinaire* tas, Graphe* g, int (*heuristique)(int, int));

// Affichage et libération
void afficher_chemin(AStarState* state, int origine, int but);
void afficher_resultat_A_star(AStarState * resultat, int taille);
void liberer_a_star(AStarState* state);

// Fonctions utilitaires pour tests
void a_star_main(int origine, int but, Graphe* g);
void a_star_main_euclidienne(int origine, int but, Graphe* g);
void a_star_main_tchebychev(int origine, int but, Graphe* g);
void a_star_main_all(int origine, int but, Graphe* g);


#endif // DFS_H
