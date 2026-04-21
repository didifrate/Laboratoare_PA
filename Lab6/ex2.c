// in-order: stanga -> nod -> dreapta 
// valorile din stanga unui nod sunt mai mici
// valorile din dreapta unui nod sunt mai mari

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
struct Node* createNode(int value) { // functia de alocare in vector
    // initializeaza urmatorul nod disponibil din vector
    noduri[k].data = value;           // seteaza valoarea
    noduri[k].left = NULL;            // fara copil stang
    noduri[k].right = NULL;           // fara copil drept
    k++;                              // trece la pozitia urmatoare
    return &noduri[k - 1];            // intoarce adresa nodului creat
}

// Citeste arborele
struct Node* readTree() {            // citire recursiva
    int x;                            // valoarea citita pentru nodul curent
    scanf("%d", &x);                 // citire din input

    // -1 inseamna nod lipsa
    if (x == -1)                       // cazul de baza
        return NULL;                   // subarbore gol

    struct Node* root = createNode(x); // nodul curent
    (*root).left = readTree();         // construim subarborele stang
    (*root).right = readTree();        // construim subarborele drept

    return root;                       // intoarce radacina subarborelui
}

/*
   Verifica daca arborele este BST folosind in-order.
   prev = ultima valoare vizitata
   first = 1 doar la primul nod vizitat
*/
int checkBST(struct Node* root, int* prev, int* first) { 
    if (root == NULL)                                 // subarbore gol
        return 1; // un subarbore gol este BST

    if (checkBST((*root).left, prev, first) == 0)      // verifica stanga
        return 0;                                      // oprire la esec

    // verificam ordinea strict crescatoare a in-order-ului
    if ((*first) == 0 && (*root).data <= (*prev))      // ordine incalcata
        return 0;                                      // nu e BST

    *prev = (*root).data;   // actualizam ultima valoare vizitata
    *first = 0;             // nu mai suntem la primul nod

    return checkBST((*root).right, prev, first);       // verifica dreapta
}

/* Functia finala */
int isBST(struct Node* root) {        // wrapper pentru verificare
    int prev = 0;                     // ultima valoare vizitata la in-order
    int first = 1;                    // marker pentru primul nod vizitat
    return checkBST(root, &prev, &first); // porneste verificarea
}

int main() {                               
    struct Node* root;                     // radacina arborelui citit

    printf("Introdu arborele (-1 pentru nod lipsa):\n"); 
    root = readTree();                     // citeste arborele

    if (isBST(root))                       // verifica daca e BST
        printf("Arborele este BST.\n");   // caz pozitiv
    else                                   // altfel
        printf("Arborele NU este BST.\n"); // caz negativ

    return 0;                              // terminare cu succes
}