// post-order pentru a afla inaltimea subarborilor mai intai, apoi verificam daca diferenta este mai mare de 1

#include <stdio.h>

#define MAXN 1000 // numarul maxim de noduri din arbore

struct Node {
    int data;               // valoarea din nod
    struct Node* left;      // copil stang
    struct Node* right;     // copil drept
};

struct Node noduri[MAXN];   // memorie statica pentru noduri
int k = 0;                  // numarul curent de noduri alocate

/* Creeaza un nod nou in vector */
struct Node* createNode(int value) {
    // initializeaza urmatorul nod disponibil din vector
    noduri[k].data = value;
    noduri[k].left = NULL;
    noduri[k].right = NULL;
    k++;
    return &noduri[k - 1];
}

/* Citeste arborele */
struct Node* readTree() {
    int x;                  // valoarea citita pentru nodul curent
    scanf("%d", &x);

    if (x == -1)
        return NULL;

    struct Node* root = createNode(x); // nodul curent
    (*root).left = readTree(); // citeste subarborele stang
    (*root).right = readTree(); // citeste subarborele drept

    return root;
}

/* Verifica arborele in post-order */
int checkBalanced(struct Node* root) {
    if (root == NULL)
        return 0; // inaltimea unui subarbore gol

    int left = checkBalanced((*root).left);   // inaltimea subarborelui stang
    if (left == -1)
        return -1;

    int right = checkBalanced((*root).right); // inaltimea subarborelui drept
    if (right == -1)
        return -1;

    // daca diferenta de inaltime e mai mare de 1, nu e echilibrat
    if (left - right > 1 || right - left > 1)
        return -1;

    if (left > right)// returneaza inaltimea subarborelui curent
        return left + 1;
    else
        return right + 1;
}

int isBalanced(struct Node* root) {
    // checkBalanced intoarce -1 daca exista un dezechilibru
    if (checkBalanced(root) == -1)
        return 0;
    return 1;
}

int main() {
    struct Node* root;       // radacina arborelui citit

    printf("Introdu arborele (-1 pentru nod lipsa):\n");
    root = readTree();

    if (isBalanced(root))
        printf("Arborele este echilibrat.\n");
    else
        printf("Arborele NU este echilibrat.\n");

    return 0;
}

// Exemple input:
// 10 5 -1 -1 15 -1 -1 -> arbore echilibrat
// 10 5 -1 -1 15 12 -1 -1 -1 -> arbore neechilibrat