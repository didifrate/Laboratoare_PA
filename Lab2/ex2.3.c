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
    newNode->prev = current; // setam legatura inapoi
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
// numara cate elemente are lista
int countNodes(struct List* list) // calculeaza numarul de noduri
{
    int count = 0; // contor elemente
    struct Node* current = list->head; // pornim de la cap

    while (current != NULL) // parcurgem lista
    {
        count++; // incrementam contorul
        current = current->next; // avansam
    }

    return count; // returnam numarul de noduri
}

//////////////////////////////////////////////////
// gaseste nodul de la mijloc
struct Node* findMiddle(struct List* list) // returneaza nodul din mijloc
{
    int count = countNodes(list); // numaram elementele

    if (count == 0) // lista goala
    {
        return NULL; // nu exista mijloc
    }

    int middlePos = count / 2; // pozitia mijlocului
    struct Node* current = list->head; // pornim de la cap
    int i; // contor

    for (i = 0; i < middlePos; i++) // avansam pana la mijloc
    {
        current = current->next; // avansam
    }

    return current; // returnam nodul gasit
}

//////////////////////////////////////////////////
// sterge un nod dat
void deleteNode(struct List* list, struct Node* nodeToDelete) // elimina un nod
{
    if (list->head == NULL || nodeToDelete == NULL) // verificari
    {
        return; // iesim
    }

    if (nodeToDelete == list->head) // stergem capul
    {
        list->head = nodeToDelete->next; // mutam capul

        if (list->head != NULL) // daca mai avem elemente
        {
            list->head->prev = NULL; // capul nu mai are anterior
        }

        return; // iesim
    }

    if (nodeToDelete->prev != NULL) // legam anteriorul
    {
        nodeToDelete->prev->next = nodeToDelete->next; // sarim peste nod
    }

    if (nodeToDelete->next != NULL) // legam urmatorul
    {
        nodeToDelete->next->prev = nodeToDelete->prev; // ajustam legatura inapoi
    }
}

//////////////////////////////////////////////////
int main() // punctul de intrare in program
{
    struct List list; // lista principala
    list.head = NULL; // initial este goala

    int n, x; // n = numar elemente, x = valoare citita
    int i; // contor

    printf("Cate elemente are lista? "); 
    scanf("%d", &n); // citim n

    printf("Introdu elementele:\n"); 
    for (i = 0; i < n; i++) // citim n elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list, x); // inseram la final
    }

    printf("\nLista initiala este:\n"); 
    printList(&list); // afisam lista

    struct Node* middle = findMiddle(&list); // gasim mijlocul

    if (middle != NULL) // daca exista un mijloc
    {
        printf("Elementul de la mijloc este: %d\n", middle->data); 
        deleteNode(&list, middle); // stergem nodul de la mijloc

        printf("Lista dupa stergerea elementului de la mijloc este:\n"); 
        printList(&list); // afisam lista
    }
    else
    {
        printf("Lista este goala.\n"); 
    }

    return 0; 
}