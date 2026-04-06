#include <stdio.h>

#define MAX 100

//enqueue se face în stiva1
//dequeue se face din stiva2


/* STIVA 1 */
int s1[MAX];
int top1 = -1;

/* STIVA 2 */
int s2[MAX];
int top2 = -1;

/* functii pentru stiva 1 */
// returneaza 1 daca stiva 1 este goala, altfel 0
int isEmpty1() {
    return top1 == -1;
}

// returneaza 1 daca stiva 1 este plina, altfel 0
int isFull1() {
    return top1 == MAX - 1;
}

// adauga un element in stiva 1
void push1(int x) {
    if (isFull1()) {
        printf("Stiva 1 este plina.\n");
        return;
    }
    top1++;
    s1[top1] = x;
}

// scoate si returneaza varful din stiva 1; -1 daca e goala
int pop1() {
    if (isEmpty1()) {
        return -1;
    }
    int val = s1[top1];
    top1--;
    return val;
}

/* functii pentru stiva 2 */
// returneaza 1 daca stiva 2 este goala, altfel 0
int isEmpty2() {
    return top2 == -1;
}

// returneaza 1 daca stiva 2 este plina, altfel 0
int isFull2() {
    return top2 == MAX - 1;
}

// adauga un element in stiva 2
void push2(int x) {
    if (isFull2()) {
        printf("Stiva 2 este plina.\n");
        return;
    }
    top2++;
    s2[top2] = x;
}

// scoate si returneaza varful din stiva 2; -1 daca e goala
int pop2() {
    if (isEmpty2()) {
        return -1;
    }
    int val = s2[top2];
    top2--;
    return val;
}

/* verifica daca "coada" este goala */
// returneaza 1 daca ambele stive sunt goale, altfel 0
int queueIsEmpty() {
    return isEmpty1() && isEmpty2();
}

/* adaugare in coada */
// adauga un element la finalul cozii (in stiva 1)
void enqueue(int x) {
    push1(x);
}

/* eliminare din coada */
// scoate si returneaza elementul din fata cozii; -1 daca e goala
int dequeue() {
    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return -1;
    }

    if (isEmpty2()) {
        while (!isEmpty1()) {
            push2(pop1());
        }
    }

    return pop2();
}

/* elementul din fata cozii */
// returneaza elementul din fata cozii fara a-l elimina
int peek() {
    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return -1;
    }

    if (isEmpty2()) {
        while (!isEmpty1()) {
            push2(pop1());
        }
    }

    return s2[top2];
}

/* afisare coada */
// afiseaza coada in ordine FIFO
void afisareCoada() {
    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return;
    }

    printf("Coada: ");

    for (int i = top2; i >= 0; i--) {
        printf("%d ", s2[i]);
    }

    for (int i = 0; i <= top1; i++) {
        printf("%d ", s1[i]);
    }

    printf("\n");
}

// exemplu de utilizare a cozii implementate cu doua stive
int main() {
    enqueue(10);
    enqueue(20);
    enqueue(30);

    afisareCoada();

    printf("Dequeue: %d\n", dequeue());
    afisareCoada();

    enqueue(40);
    afisareCoada();

    printf("Peek: %d\n", peek());
    printf("Dequeue: %d\n", dequeue());
    afisareCoada();

    return 0;
}