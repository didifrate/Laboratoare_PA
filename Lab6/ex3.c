// pre-order: nod -> stanga -> dreapta

#include <stdio.h> // pentru printf/scanf

#define MAXN 1000 // numarul maxim de noduri din arbore

struct Node {              // definitia unui nod de arbore
    int data;               // valoarea din nod
    struct Node* left;      // copil stang
    struct Node* right;     // copil drept
};                         // sfarsit struct Node

struct Node noduri[MAXN];   // memorie statica pentru noduri
int k = 0;                  // numarul curent de noduri alocate

/* Creeaza un nod nou in vector */
struct Node* createNode(int x) { // functia de alocare in vector
    noduri[k].data = x;           // seteaza valoarea
    noduri[k].left = NULL;        // fara copil stang
    noduri[k].right = NULL;       // fara copil drept
    k++;                          // trece la pozitia urmatoare
    return &noduri[k - 1];        // intoarce adresa nodului creat
}

/* Citeste arborele: -1 inseamna nod lipsa */
struct Node* readTree() {          // citire recursiva
    int x;                           // valoarea citita pentru nodul curent
    scanf("%d", &x);                // citire din input

    if (x == -1)                     // cazul de baza
        return NULL;                 // subarbore gol

    struct Node* root = createNode(x); // nodul curent
    (*root).left = readTree();         // construim subarborele stang
    (*root).right = readTree();        // construim subarborele drept

    return root;                      // intoarce radacina subarborelui
}

/*
   Gaseste LCA pentru x si y.
   Daca nodul curent este x sau y, il intoarce.
   Cauta apoi in stanga si in dreapta.
*/
struct Node* findLCA(struct Node* root, int x, int y) { // cauta LCA
    if (root == NULL)                                   // subarbore gol
        return NULL;                                    // nu gasim nimic

    if ((*root).data == x || (*root).data == y)         // daca e x sau y
        return root;                                     // intoarce nodul

    struct Node* left = findLCA((*root).left, x, y);    // cauta in stanga
    struct Node* right = findLCA((*root).right, x, y);  // cauta in dreapta

    if (left != NULL && right != NULL)                 // gasite pe ambele
        return root;                                    // LCA este aici

    if (left != NULL)                                   // daca e in stanga
        return left;                                    // returneaza stanga

    return right;                                       // altfel, dreapta
}

int main() {                          // punctul de intrare
    struct Node* root;                // radacina arborelui citit
    struct Node* lca;                 // LCA gasit
    int x, y;                         // valorile cautate

    printf("Introdu arborele (-1 pentru nod lipsa):\n"); // mesaj
    root = readTree();               // citeste arborele

    printf("Introdu cele doua valori: "); // cere valori
    scanf("%d %d", &x, &y);               // citeste valori

    lca = findLCA(root, x, y);        // calculeaza LCA

    if (lca != NULL)                  // daca am gasit LCA
        printf("LCA este: %d\n", (*lca).data); // afiseaza valoarea
    else                               // daca nu exista
        printf("Nu exista.\n");        // mesaj

    return 0;                          // terminare cu succes
}