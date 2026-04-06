#include <stdio.h>

#define MAX 100

int v[MAX];
int top1 = -1;
int top2 = MAX;

/* verifică dacă nu mai este loc în vector */
int isFull() {
    return top1 + 1 == top2;
}

/* verifică dacă stiva 1 este goală */
int isEmpty1() {
    return top1 == -1;
}

/* verifică dacă stiva 2 este goală */
int isEmpty2() {
    return top2 == MAX;
}

/* adaugă în stiva 1 */
void push1(int x) {
    if (isFull()) {
        printf("Nu mai este loc. Stiva 1 nu poate primi elemente.\n");
        return;
    }

    top1++;
    v[top1] = x;
}

/* adaugă în stiva 2 */
void push2(int x) {
    if (isFull()) {
        printf("Nu mai este loc. Stiva 2 nu poate primi elemente.\n");
        return;
    }

    top2--;
    v[top2] = x;
}

/* scoate din stiva 1 */
int pop1() {
    if (isEmpty1()) {
        printf("Stiva 1 este goala.\n");
        return -1;
    }

    int val = v[top1];
    top1--;
    return val;
}

/* scoate din stiva 2 */
int pop2() {
    if (isEmpty2()) {
        printf("Stiva 2 este goala.\n");
        return -1;
    }

    int val = v[top2];
    top2++;
    return val;
}

/* afișează stiva 1 */
void afisareStiva1() {
    if (isEmpty1()) {
        printf("Stiva 1 este goala.\n");
        return;
    }

    printf("Stiva 1: ");
    for (int i = 0; i <= top1; i++) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

/* afișează stiva 2 */
void afisareStiva2() {
    if (isEmpty2()) {
        printf("Stiva 2 este goala.\n");
        return;
    }

    printf("Stiva 2: ");
    for (int i = MAX - 1; i >= top2; i--) {
        printf("%d ", v[i]);
    }
    printf("\n");
}

int main() {
    /* umplem stivele */
    push1(10);
    push1(20);
    push1(30);

    push2(100);
    push2(200);
    push2(300);

    afisareStiva1();
    afisareStiva2();

    /* golim stivele */
    printf("Pop din stiva 1: %d\n", pop1());
    printf("Pop din stiva 1: %d\n", pop1());

    printf("Pop din stiva 2: %d\n", pop2());
    printf("Pop din stiva 2: %d\n", pop2());

    afisareStiva1();
    afisareStiva2();

    return 0;
}