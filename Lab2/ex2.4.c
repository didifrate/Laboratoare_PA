#include <stdio.h> // biblioteca pentru printf/scanf

struct Node // definim structura unui nod
{
    int data; // valoarea stocata in nod
    struct Node* next; // pointer catre urmatorul nod
};

struct List // definim structura listei
{
    struct Node* head; // primul nod din lista
};

struct Node nodes[100]; // zona fixa pentru noduri
int used = 0; // nr noduri folosite

//////////////////////////////////////////////////
// creeaza nod nou
struct Node* createNode(int value) // aloca un nod din zona fixa
{
    nodes[used].data = value; // punem valoarea
    nodes[used].next = NULL; // initial, next este NULL
    used++; // marcam nodul ca folosit
    return &nodes[used - 1]; // returnam adresa nodului creat
}

//////////////////////////////////////////////////
// adaugare la final
void insertEnd(struct List* list, int value) // inserare la final
{
    struct Node* newNode = createNode(value); // cream nodul nou

    if (list->head == NULL) // lista goala
    {
        list->head = newNode; // capul devine nodul nou
        return; // iesim
    }

    struct Node* current = list->head; // pornim de la cap
    while (current->next != NULL) // mergem pana la ultimul nod
    {
        current = current->next; // avansam
    }

    current->next = newNode; // legam nodul la final
}

//////////////////////////////////////////////////
// afisare lista
void printList(struct List* list) // afisare lista
{
    struct Node* current = list->head; // pornim de la cap

    while (current != NULL) // parcurgem lista
    {
        printf("%d ", current->data); // afisam valoarea
        current = current->next; // avansam
    }
    printf("\n"); // linie noua
}

//////////////////////////////////////////////////
// inversare iterativa
void reverseIterative(struct List* list) // inverseaza lista iterativ
{
    struct Node* prev = NULL; // nod anterior
    struct Node* current = list->head; // nod curent
    struct Node* next = NULL; // nod urmator

    while (current != NULL) // parcurgem lista
    {
        next = current->next; // salvam urmatorul
        current->next = prev; // inversam legatura
        prev = current; // mutam prev
        current = next; // avansam
    }

    list->head = prev; // actualizam capul
}

//////////////////////////////////////////////////
// functie auxiliara pentru recursiv
struct Node* reverseRecursiveFunction(struct Node* current, struct Node* prev) // helper recursiv
{
    if (current == NULL) // caz de baza
    {
        return prev; // noul cap
    }

    struct Node* next = current->next; // salvam urmatorul
    current->next = prev; // inversam legatura

    return reverseRecursiveFunction(next, current); // continuam recursia
}

//////////////////////////////////////////////////
// inversare recursiva
void reverseRecursive(struct List* list) // inverseaza lista recursiv
{
    list->head = reverseRecursiveFunction(list->head, NULL); // actualizam capul
}

//////////////////////////////////////////////////
int main() // punctul de intrare in program
{
    struct List list1; // lista pentru inversare iterativa
    struct List list2; // lista pentru inversare recursiva
    list1.head = NULL; // initial este goala
    list2.head = NULL; // initial este goala

    int n, x; // n = numar elemente, x = valoare citita
    int i; // contor

    printf("Cate elemente are lista? "); 
    scanf("%d", &n); // citim n

    printf("Introdu elementele:\n"); 
    for (i = 0; i < n; i++) // citim n elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list1, x); // inseram in prima lista
        insertEnd(&list2, x); // inseram in a doua lista
    }

    printf("\nLista initiala este:\n"); 
    printList(&list1); // afisam lista

    reverseIterative(&list1); // inversare iterativa
    printf("\nLista inversata iterativ este:\n"); 
    printList(&list1); // afisam lista

    reverseRecursive(&list2); // inversare recursiva
    printf("\nLista inversata recursiv este:\n"); 
    printList(&list2); // afisam lista

    return 0; // terminam programul
}