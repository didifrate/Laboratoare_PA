#include <stdio.h>

#define MAX 100

/* ==================== STIVA ==================== */

typedef struct {
    int v[MAX];
    int top;
} Stack;

/* Initializeaza stiva */
void initStack(Stack *s) {
    s->top = -1;
}

/* Verifica daca stiva este goala */
int isEmptyStack(Stack *s) {
    return s->top == -1;
}

/* Verifica daca stiva este plina */
int isFullStack(Stack *s) {
    return s->top == MAX - 1;
}

/* Adauga un element in stiva */
void push(Stack *s, int x) {
    if (isFullStack(s)) {
        printf("Stiva este plina!\n");
        return;
    }
    s->v[++s->top] = x;
}

/* Scoate elementul din varful stivei */
int pop(Stack *s) {
    if (isEmptyStack(s)) {
        printf("Stiva este goala!\n");
        return -1;
    }
    return s->v[s->top--];
}

/* Returneaza elementul din varful stivei fara sa il scoata */
int peekStack(Stack *s) {
    if (isEmptyStack(s)) {
        printf("Stiva este goala!\n");
        return -1;
    }
    return s->v[s->top];
}

void displayStack(Stack *s) {
    int i;
    if (isEmptyStack(s)) {
        printf("Stiva este goala.\n");
        return;
    }

    printf("Stiva: ");
    for (i = s->top; i >= 0; i--) {
        printf("%d ", s->v[i]);
    }
    printf("\n");
}

/* ==================== COADA ==================== */

typedef struct {
    int v[MAX];
    int front, rear;
} Queue;

/* Initializeaza coada */
void initQueue(Queue *q) {
    q->front = 0;
    q->rear = -1;
}

/* Verifica daca coada este goala */
int isEmptyQueue(Queue *q) {
    return q->front > q->rear;
}

/* Verifica daca coada este plina */
int isFullQueue(Queue *q) {
    return q->rear == MAX - 1;
}

/* Adauga un element in coada */
void enqueue(Queue *q, int x) {
    if (isFullQueue(q)) {
        printf("Coada este plina!\n");
        return;
    }
    q->v[++q->rear] = x;
}

/* Scoate primul element din coada */
int dequeue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("Coada este goala!\n");
        return -1;
    }
    return q->v[q->front++];
}

/* Returneaza primul element din coada fara sa il scoata */
int peekQueue(Queue *q) {
    if (isEmptyQueue(q)) {
        printf("Coada este goala!\n");
        return -1;
    }
    return q->v[q->front];
}

void displayQueue(Queue *q) {
    int i;
    if (isEmptyQueue(q)) {
        printf("Coada este goala.\n");
        return;
    }

    printf("Coada: ");
    for (i = q->front; i <= q->rear; i++) {
        printf("%d ", q->v[i]);
    }
    printf("\n");
}

/* ==================== MAIN ==================== */

int main() {
    Stack s;
    Queue q;

    initStack(&s);
    initQueue(&q);

    /* Test stiva */
    push(&s, 10);
    push(&s, 20);
    push(&s, 30);
    displayStack(&s);
    printf("Peek stiva: %d\n", peekStack(&s));
    printf("Pop: %d\n", pop(&s));
    displayStack(&s);

    /* Test coada */
    enqueue(&q, 1);
    enqueue(&q, 2);
    enqueue(&q, 3);
    displayQueue(&q);
    printf("Peek coada: %d\n", peekQueue(&q));
    printf("Dequeue: %d\n", dequeue(&q));
    displayQueue(&q);

    return 0;
}