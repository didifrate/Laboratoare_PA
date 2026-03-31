#include <stdio.h> // biblioteca pentru printf/scanf

struct Node // definim structura unui nod
{
    int data; // valoarea stocata in nod
    struct Node* next; // pointer catre urmatorul nod
    struct Node* prev; // pointer catre nodul anterior
};

struct List // definim structura listei
{
    struct Node* head; // primul nod din lista
};

struct Node nodes[100]; // zona fixa pentru noduri
int used = 0; // nr noduri folosite

//////////////////////////////////////////////////
// creeaza un nod nou
struct Node* createNode(int value) // aloca un nod din zona fixa
{
    nodes[used].data = value; // punem valoarea
    nodes[used].next = NULL; // initial, next este NULL
    nodes[used].prev = NULL; // initial, prev este NULL
    used++; // marcam nodul ca folosit
    return &nodes[used - 1]; // returnam adresa nodului creat
}

//////////////////////////////////////////////////
// adaugare la final in lista dublu inlantuita circulara
void insertEnd(struct List* list, int value) // inserare la final
{
    struct Node* newNode = createNode(value); // cream nodul nou

    // daca lista este goala
    if (list->head == NULL) // lista nu are elemente
    {
        list->head = newNode; // capul devine nodul nou
        newNode->next = newNode; // legam circular next
        newNode->prev = newNode; // legam circular prev
        return; 
    }

    struct Node* last = list->head->prev; // ultimul nod din lista

    newNode->next = list->head; // legam spre cap
    newNode->prev = last; // legam spre ultimul

    last->next = newNode; // ultimul nod pointeaza spre noul nod
    list->head->prev = newNode; // capul pointeaza inapoi spre noul nod
}

//////////////////////////////////////////////////
// afisare lista
void printList(struct List* list) // afiseaza toate elementele
{
    if (list->head == NULL) // lista goala
    {
        printf("Lista este goala.\n");
        return; 
    }

    struct Node* current = list->head; // pornim de la cap

    do // parcurgem circular pana revenim la cap
    {
        printf("%d ", current->data); // afisam valoarea
        current = current->next; // avansam
    }
    while (current != list->head); // conditia de oprire

    printf("\n"); // linie noua
}

//////////////////////////////////////////////////
// cautare minim
int findMin(struct List* list) // gaseste minimul
{
    if (list->head == NULL) // lista goala
    {
        return -1; // semnal pentru lista goala
    }

    int min; // valoarea minima
    struct Node* current = list->head; // pornim de la cap

    min = current->data; // initializam minimul
    current = current->next; // trecem la urmatorul

    while (current != list->head) // parcurgem pana revenim la cap
    {
        if (current->data < min) // verificam minimul
        {
            min = current->data; // actualizam minimul
        }
        current = current->next; // avansam
    }

    return min; // returnam minimul
}

//////////////////////////////////////////////////
// cautare maxim
int findMax(struct List* list) // gaseste maximul
{
    if (list->head == NULL) // lista goala
    {
        return -1; // semnal pentru lista goala
    }

    int max; // valoarea maxima
    struct Node* current = list->head; // pornim de la cap

    max = current->data; // initializam maximul
    current = current->next; // trecem la urmatorul

    while (current != list->head) // parcurgem pana revenim la cap
    {
        if (current->data > max) // verificam maximul
        {
            max = current->data; // actualizam maximul
        }
        current = current->next; // avansam
    }

    return max; // returnam maximul
}

//////////////////////////////////////////////////
int main() // punctul de intrare in program
{
    struct List list; // lista principala
    list.head = NULL; // initial este goala

    int n, x; // n = numar elemente, x = valoare citita

    printf("Cate elemente vrei in lista? "); 
    scanf("%d", &n); // citim n

    printf("Introdu elementele:\n"); 
    for (int i = 0; i < n; i++) // citim n elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list, x); // inseram la final
    }

    printf("\nLista dublu inlantuita circulara este:\n"); 
    printList(&list); // afisam lista

    if (list.head != NULL) // daca lista nu este goala
    {
        printf("Minimul este: %d\n", findMin(&list)); // afisam minimul
        printf("Maximul este: %d\n", findMax(&list)); // afisam maximul
    }

    return 0; 
}