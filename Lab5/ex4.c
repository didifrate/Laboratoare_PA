#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100

/* ==================== COADA ==================== */

int coada[MAX];
int front = 0;
int rear = -1;
int nrElemente = 0;

/* verifică dacă coada este goală */
int queueIsEmpty() {
    return nrElemente == 0;
}

/* verifică dacă coada este plină */
int queueIsFull() {
    return nrElemente == MAX;
}

/* adaugă un element la finalul cozii */
void enqueue(int x) {
    if (queueIsFull()) {
        printf("Coada este plina.\n");
        return;
    }

    rear = (rear + 1) % MAX;// pentru a face coada circulară
    coada[rear] = x;// adaugă elementul la final
    nrElemente++;
}

/* scoate primul element din coadă */
int dequeue() {
    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return -1;
    }

    int val = coada[front];
    front = (front + 1) % MAX;// mută front la următorul element
    nrElemente--;
    return val;
}

/* afișează coada curentă */
void afisareCoada() {
    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return;
    }

    printf("Jucatori in coada: ");
    for (int i = 0; i < nrElemente; i++) {
        int idx = (front + i) % MAX;// indexul elementului curent în coadă
        printf("%d ", coada[idx]);
    }
    printf("\n");
}

/* ==================== PROGRAM PRINCIPAL ==================== */

int main() {
    int x;
    int ordine[MAX];   // aici salvăm ordinea eliminării
    int k = 0;         // câți jucători am salvat în ordine

    srand(time(NULL)); // inițializare pentru random 

    printf("Introdu numarul de jucatori: ");
    scanf("%d", &x);

    if (x <= 0 || x > MAX) {
        printf("Numar invalid de jucatori.\n");
        return 0;
    }

    /* punem jucătorii în coadă: 1, 2, 3, ..., x */
    for (int i = 1; i <= x; i++) {
        enqueue(i);
    }

    printf("\n=== START JOC ===\n");
    afisareCoada();
    printf("\n");

    /* jocul continuă cât timp rămân mai mult de 1 jucător */
    while (nrElemente > 1) {
        /* generăm un număr random între 1 și nrElemente */
        int hotPotato = rand() % nrElemente + 1;

        printf("Numarul random (hot potato) = %d\n", hotPotato);

        /* rotim coada de hotPotato - 1 ori
           adică scoatem din față și punem la final */
        for (int i = 1; i < hotPotato; i++) {
            int jucator = dequeue();
            enqueue(jucator);
        }

        /* următorul scos este eliminat */
        int eliminat = dequeue();
        printf("Jucator eliminat: %d\n", eliminat);

        /* îl salvăm în ordinea eliminării */
        ordine[k++] = eliminat;

        /* afișăm coada după eliminare */
        afisareCoada();
        printf("\n");
    }

    /* ultimul jucător rămas este câștigătorul */
    int castigator = dequeue();
    ordine[k++] = castigator;

    printf("Ultimul jucator ramas este: %d\n", castigator);

    /* afișare descrescătoare:
       de la ultimul rămas la primul eliminat */
    printf("\n=== AFISARE FINALA (de la ultimul ramas la primul iesit) ===\n");
    for (int i = k - 1; i >= 0; i--) {
        printf("%d ", ordine[i]);
    }
    printf("\n");

    return 0;
}