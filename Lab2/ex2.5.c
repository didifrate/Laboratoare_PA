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

struct Node nodes[200]; // zona fixa pentru noduri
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
// adauga la final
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
// afiseaza lista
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
// combina doua liste
void combineLists(struct List* list1, struct List* list2) // concateneaza listele
{
    if (list1->head == NULL) // daca prima lista e goala
    {
        list1->head = list2->head; // capul devine lista a doua
        return; // iesim
    }

    struct Node* current = list1->head; // pornim de la cap

    while (current->next != NULL) // mergem pana la ultimul nod
    {
        current = current->next; // avansam
    }

    current->next = list2->head; // legam lista a doua
}

//////////////////////////////////////////////////
int main() // punctul de intrare in program
{
    struct List list1; // prima lista
    struct List list2; // a doua lista
    list1.head = NULL; // initial este goala
    list2.head = NULL; // initial este goala

    int n1, n2, x; // n1/n2 = numar elemente, x = valoare citita
    int i; // contor

    printf("Cate elemente are prima lista? "); 
    scanf("%d", &n1); // citim n1

    printf("Introdu elementele primei liste:\n"); 
    for (i = 0; i < n1; i++) // citim n1 elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list1, x); // inseram in prima lista
    }

    printf("Cate elemente are a doua lista? "); 
    scanf("%d", &n2); // citim n2

    printf("Introdu elementele celei de-a doua liste:\n"); 
    for (i = 0; i < n2; i++) // citim n2 elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list2, x); // inseram in a doua lista
    }

    printf("\nPrima lista este:\n"); 
    printList(&list1); // afisam prima lista

    printf("A doua lista este:\n"); 
    printList(&list2); // afisam a doua lista

    combineLists(&list1, &list2); // combinam listele

    printf("\nLista finala combinata este:\n"); 
    printList(&list1); // afisam lista combinata

    return 0; // terminam programul
}