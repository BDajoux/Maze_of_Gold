#include <stdio.h>
#include <stdlib.h>
#include "sdd.h"


File *creer_file(int taille) {
    File *file = malloc(sizeof(File));
    if (file == NULL) {
        return NULL; 
    }
    file->elements = malloc(taille * sizeof(int));
    if (file->elements == NULL) {
        free(file);
        return NULL; 
    }
    file->debut = 0;
    file->fin = 0;
    file->taille = taille;
    return file;
}

void detruire_file(File *file) {
    if (file != NULL) {
        free(file->elements);
        free(file);
    }
}

int est_vide_file(File *file) {
    return file->debut == file->fin;
}

int est_pleine(File *file) {
    return (file->fin + 1) % file->taille == file->debut;
}

int enfiler(File *file, int element) {
    if (est_pleine(file)) {
        return -1;
    }
    file->elements[file->fin] = element;
    file->fin = (file->fin + 1) % file->taille;
    return 0;
}

int defiler(File *file, int *element) {
    if (est_vide_file(file)) {
        return -1;
    }
    *element = file->elements[file->debut];
    file->debut = (file->debut + 1) % file->taille;
    return 0;
}

int premier(File *file, int *element) {
    if (est_vide_file(file)) {
        return -1;
    }
    *element = file->elements[file->debut];
    return 0;
}

void afficher_file(File *file) {
    if (est_vide_file(file)) {
        printf("La file est vide.\n");
        return;
    }
    printf("Elements de la file: ");
    int i = file->debut;
    while (i != file->fin) {
        printf("%d ", file->elements[i]);
        i = (i + 1) % file->taille;
    }
    printf("\n");
}

void init_tas(TasBinaire *tas) {
    tas->taille = 0;
}

void echanger(Noeud *a, Noeud *b) {
    Noeud tmp = *a;
    *a = *b;
    *b = tmp;
}

void inserer_tas(TasBinaire *tas, Noeud n) {
    int i = tas->taille++;
    tas->tab[i] = n;
    // Remonter le noeud pour restaurer la propriété du tas
    while (i > 0) {
        int parent = (i - 1) / 2;
        if (tas->tab[i].priorite > tas->tab[parent].priorite) {
            echanger(&tas->tab[i], &tas->tab[parent]);
            i = parent;
        } else {
            break;
        }
    }
}

Noeud extraire_max(TasBinaire *tas) {
    Noeud max = tas->tab[0];
    tas->tab[0] = tas->tab[--tas->taille];
    int i = 0;
    // Redescendre le noeud pour restaurer la propriété du tas
    while (1) {
        int gauche = 2 * i + 1;
        int droite = 2 * i + 2;
        int plus_grand = i;

        if (gauche < tas->taille && tas->tab[gauche].priorite > tas->tab[plus_grand].priorite)
            plus_grand = gauche;
        if (droite < tas->taille && tas->tab[droite].priorite > tas->tab[plus_grand].priorite)
            plus_grand = droite;

        if (plus_grand != i) {
            echanger(&tas->tab[i], &tas->tab[plus_grand]);
            i = plus_grand;
        } else {
            break;
        }
    }
    return max;
}

int est_vide_tas(TasBinaire *tas) {
    return tas->taille == 0;
}



Node* create_node(int key) {
    Node* new_node = malloc(sizeof(Node));
    new_node->key = key;
    new_node->weight = 0; 
    new_node->left = new_node->right = NULL;
    return new_node;
}

Node* insert(Node* root, int key) {
    if (root == NULL) return create_node(key);
    if (key < root->key)
        root->left = insert(root->left, key);
    else if (key > root->key)
        root->right = insert(root->right, key);
    // Si key == root->key, on ne fait rien (pas de doublons)
    return root;
}


Node* search(Node* root, int key) {
    if (root == NULL || root->key == key) return root;
    if (key < root->key)
        return search(root->left, key);
    else
        return search(root->right, key);
}


Node* find_min(Node* node) {
    while (node->left != NULL)
        node = node->left;
    return node;
}

Node* delete(Node* root, int key) {
    if (root == NULL) return NULL;

    if (key < root->key)
        root->left = delete(root->left, key);
    else if (key > root->key)
        root->right = delete(root->right, key);
    else {
        // Noeud trouvé
        if (root->left == NULL) {
            Node* temp = root->right;
            free(root);
            return temp;
        } else if (root->right == NULL) {
            Node* temp = root->left;
            free(root);
            return temp;
        } else {
            Node* temp = find_min(root->right);
            root->key = temp->key;
            root->right = delete(root->right, temp->key);
        }
    }
    return root;
}

int count_nodes(Node* root) {
    if (root == NULL) return 0;
    return 1 + count_nodes(root->left) + count_nodes(root->right);
}

void print_tree(Node* root, int level) {
    if (root == NULL) return;

    print_tree(root->right, level + 1);void exploration_destination_inconnue(int depart, int destination, int* score, int * ch, int * nb_noeuds);

    for (int i = 0; i < level; i++)
        printf("    ");
    printf("%d\n", root->key);

    print_tree(root->left, level + 1);
}

void inorder(Node* root) {
    if (root != NULL) {
        inorder(root->left);
        printf("clé : %d, poids : %d ", root->key, root->weight);
        inorder(root->right);
    }
}

void free_tree(Node* root) {
    if (root != NULL) {
        free_tree(root->left);
        free_tree(root->right);
        free(root);
    }
}

