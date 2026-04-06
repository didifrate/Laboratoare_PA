#include <stdio.h>

#define MAX 100


// STIVA


// vectorul în care ținem elementele stivei
int stiva[MAX];

// top reține poziția ultimului element din stivă
// dacă top = -1, stiva este goală
int top = -1;

// verifică dacă stiva este goală
int stackIsEmpty() {
    return top == -1;
}

// verifică dacă stiva este plină
int stackIsFull() {
    return top == MAX - 1;
}

// adaugă un element în stivă
void push(int x) {
    if (stackIsFull()) {
        printf("Stiva este plina. Nu se poate face push.\n");
        return;
    }

    top++;
    stiva[top] = x;
}

// scoate ultimul element din stivă si il returneaza
int pop() {
    if (stackIsEmpty()) {
        printf("Stiva este goala. Nu se poate face pop.\n");
        return -1;
    }

    int val = stiva[top];
    top--;
    return val;
}

// afișează elementul din vârful stivei fără să-l scoată
int stackPeek() {
    if (stackIsEmpty()) {
        printf("Stiva este goala. Nu exista element de peek.\n");
        return -1;
    }

    return stiva[top];
}

// afișează stiva
void afisareStiva() {
    int i;

    if (stackIsEmpty()) {
        printf("Stiva este goala.\n");
        return;
    }

    printf("Stiva: ");
    for (i = 0; i <= top; i++) {
        printf("%d ", stiva[i]);
    }
    printf("\n");
}


  // COADA
/*front = primul introdus
rear = ultimul introdus*/

// vectorul în care ținem elementele cozii
int coada[MAX];

// front = primul element din coadă
// rear = ultimul element din coadă
int front = 0;
int rear = -1;
int nrElemente = 0;  // câte elemente sunt în coadă

// verifică dacă coada este goală
int queueIsEmpty() {
    return nrElemente == 0;
}

// verifică dacă coada este plină
int queueIsFull() {
    return nrElemente == MAX;
}

// adaugă un element în coadă
void enqueue(int x) {
    if (queueIsFull()) {
        printf("Coada este plina. Nu se poate face enqueue.\n");
        return;
    }

    rear++;
    coada[rear] = x;
    nrElemente++;
}

// scoate primul element din coadă
int dequeue() {
    if (queueIsEmpty()) {
        printf("Coada este goala. Nu se poate face dequeue.\n");
        return -1;
    }

    int val = coada[front];
    front++;
    nrElemente--;
    return val;
}

// afișează primul element din coadă fără să-l scoată
int queuePeek() {
    if (queueIsEmpty()) {
        printf("Coada este goala. Nu exista element de peek.\n");
        return -1;
    }

    return coada[front];
}

// afișează coada
void afisareCoada() {
    int i;

    if (queueIsEmpty()) {
        printf("Coada este goala.\n");
        return;
    }

    printf("Coada: ");
    for (i = front; i <= rear; i++) {
        printf("%d ", coada[i]);
    }
    printf("\n");
}

int main() {
    /* ===== Testare STIVA ===== */
    printf("=== OPERATII PE STIVA ===\n");

    push(10);
    push(20);
    push(30);

    afisareStiva();
    //afiseaza elementul din vârf
    printf("Peek stiva: %d\n", stackPeek());
    //scoate elementul din vârf si il afiseaza
    printf("Pop: %d\n", pop());

    afisareStiva();

    if (stackIsEmpty())
        printf("Stiva este goala.\n");
    else
        printf("Stiva NU este goala.\n");

    if (stackIsFull())
        printf("Stiva este plina.\n");
    else
        printf("Stiva NU este plina.\n");

    printf("\n");

    /* ===== Testare COADA ===== */
    printf("=== OPERATII PE COADA ===\n");

    enqueue(1);
    enqueue(2);
    enqueue(3);

    afisareCoada();
    // afisare primul element din coada
    printf("Peek coada: %d\n", queuePeek());
    // scoate primul element din coada si il afiseaza
    printf("Dequeue: %d\n", dequeue());

    afisareCoada();

    if (queueIsEmpty())
        printf("Coada este goala.\n");
    else
        printf("Coada NU este goala.\n");

    if (queueIsFull())
        printf("Coada este plina.\n");
    else
        printf("Coada NU este plina.\n");

    return 0;
}