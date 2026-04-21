#include <stdio.h>  // pentru printf/scanf
#include <stdlib.h> // pentru strtol
#include <string.h> // pentru strcat

#define MAX 5000  // dimensiunea maxima a stringului serializat
#define MAXN 2000 // numarul maxim de noduri din arbore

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

/* Citeste arborele: -1 = nod lipsa */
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

/* Transforma arborele in string */
void serialize(struct Node* root, char s[]) { // serializare preordine
    char temp[20];                              // buffer pt. un numar

    if (root == NULL) {                        // marker de nod lipsa
        strcat(s, "# ");                      // adauga '#'
        return;                               
    }

    sprintf(temp, "%d ", (*root).data);       // converteste valoarea
    strcat(s, temp);                            // concateneaza in s

    serialize((*root).left, s);                 // serializare stanga
    serialize((*root).right, s);                // serializare dreapta
}

/* Sare peste spatii */
void skipSpaces(char** s) {                     // sare peste spatii
    while (**s == ' ')                          // cat timp sunt spatii
        (*s)++;                                 // avanseaza pointerul
}

/* Reconstruieste arborele din string */
struct Node* deserialize(char** s) {            // deserializare
    skipSpaces(s);                              // ignora spatiile

    if (**s == '\0')                           // sfarsit de string
        return NULL;                            // nu mai sunt noduri

    if (**s == '#') {                           // marker de nod lipsa
        (*s)++;                                 // trece peste '#'
        return NULL;                            // subarbore gol
    }

    int value = strtol(*s, s, 10);              // citeste un numar
    struct Node* root = createNode(value);      // creeaza nodul

    (*root).left = deserialize(s);              // reconstruieste stanga
    (*root).right = deserialize(s);             // reconstruieste dreapta

    return root;                                // intoarce radacina
}

/* Afisare preordine pentru verificare */
void printPreorder(struct Node* root) {         // afisare preordine
    if (root == NULL) {                          // nod lipsa
        printf("# ");                           // afiseaza marker
        return;                                 
    }

    printf("%d ", (*root).data);                // afiseaza valoarea
    printPreorder((*root).left);                 // afiseaza stanga
    printPreorder((*root).right);                // afiseaza dreapta
}

int main() {                              // punctul de intrare
    struct Node* root;                    // radacina arborelui citit
    struct Node* root2;                   // radacina reconstruita
    char s[MAX] = "";                     // buffer pentru serializare
    char* p;                              // pointer pentru parsare

    printf("Introdu arborele (-1 pentru nod lipsa):\n"); 
    root = readTree();                   // citeste arborele

    serialize(root, s);                  // serializare in string
    printf("String: %s\n", s);           // afiseaza stringul

    p = s;                               // seteaza pointerul de citire
    root2 = deserialize(&p);             // reconstruieste arborele

    printf("Arbore reconstruit (preordine): "); 
    printPreorder(root2);                // afiseaza arborele
    printf("\n");                        // linie noua

    return 0;                           
}