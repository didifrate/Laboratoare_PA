#include <stdio.h> 

#define MAXN 1000 // numarul maxim de noduri din arbore

struct Node {              // definitia unui nod de arbore
    int data;               // valoarea din nod
    struct Node* left;      // copil stang
    struct Node* right;     // copil drept
};                        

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

/* Citire arbore: -1 = nod lipsa */
struct Node* readTree() {          // citire recursiva
    int x;                           // valoarea citita pentru nodul curent
    scanf("%d", &x);                // citire din input

    if (x == -1)                     // cazul de baza
        return NULL;                 // subarbore gol

    struct Node* root = createNode(x); // nodul curent
    (*root).left = readTree();         // construim subarborele stang
    (*root).right = readTree();        // construim subarborele drept
    return root;                       // intoarce radacina subarborelui
}

/* Nivelul nodului x */
int level(struct Node* root, int x, int l) {    // cauta nivelul lui x
    if (root == NULL)                            // subarbore gol
        return -1;                               // nu exista

    if ((*root).data == x)                       // am gasit nodul
        return l;                                // intoarce nivelul

    int st = level((*root).left, x, l + 1);      // cauta in stanga
    if (st != -1)                                // daca l-a gasit
        return st;                               // intoarce nivelul

    return level((*root).right, x, l + 1);       // cauta in dreapta
}

/* Parintele nodului x */
struct Node* parent(struct Node* root, int x) { // cauta parintele lui x
    if (root == NULL)                             // subarbore gol
        return NULL;                              // nu exista

    if (((*root).left != NULL && (*((*root).left)).data == x) ||
        ((*root).right != NULL && (*((*root).right)).data == x))
        return root;                              // returneaza parintele

    struct Node* st = parent((*root).left, x);    // cauta in stanga
    if (st != NULL)                               // daca gasit
        return st;                                // intoarce parintele

    return parent((*root).right, x);              // cauta in dreapta
}

/* Cauta alt nod la acelasi nivel, dar cu alt parinte */
int searchCousin(struct Node* root, int targetLevel, int currentLevel,
                 struct Node* targetParent, struct Node* currentParent) { // cauta verisori
    if (root == NULL)                                                // subarbore gol
        return 0;                                                     // nu gasim

    if (currentLevel == targetLevel) {                               // ajuns la nivel
        if (currentParent != targetParent)                           // alt parinte
            return 1;                                                // gasit verisor
        return 0;                                                    // nu e verisor
    }

    return searchCousin((*root).left, targetLevel, currentLevel + 1, targetParent, root) ||
           searchCousin((*root).right, targetLevel, currentLevel + 1, targetParent, root); // cauta in copii
}

/* Functia finala */
int hasCousin(struct Node* root, int x) { // wrapper pentru verificare
    int l = level(root, x, 0);            // nivelul nodului x
    struct Node* p = parent(root, x);     // parintele lui x

    if (l == -1 || p == NULL)             // nod inexistent sau radacina
        return 0;                         // nu are verisori

    return searchCousin(root, l, 0, p, NULL); // cauta verisori
}

int main() {                               // punctul de intrare
    struct Node* root;                     // radacina arborelui citit
    int x;                                 // valoarea nodului cautat

    printf("Introdu arborele (-1 pentru nod lipsa):\n"); // mesaj
    root = readTree();                   // citeste arborele

    printf("Introdu nodul: ");           // cere valoarea
    scanf("%d", &x);                     // citeste valoarea

    if (hasCousin(root, x))              // verifica daca are verisori
        printf("Nodul are verisori.\n"); // caz pozitiv
    else                                  // altfel
        printf("Nodul NU are verisori.\n"); // caz negativ

    return 0;                            
}