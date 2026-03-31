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
// creeaza un nod nou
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
// sterge duplicatele din lista nesortata
void removeDuplicates(struct List* list) // eliminare duplicate
{
    struct Node* current = list->head; // nodul curent

    while (current != NULL) // parcurgem lista
    {
        struct Node* runner = current; // runner cauta duplicate
        
        while (runner->next != NULL) // verificam nodurile urmatoare
        {
            if (runner->next->data == current->data) // gasim duplicat
            {
                runner->next = runner->next->next; // sarim peste duplicat
            }
            else
            {
                runner = runner->next; // avansam runner
            }
        }

        current = current->next; // avansam nodul curent
    }
}

//////////////////////////////////////////////////
int main() // punctul de intrare in program
{
    struct List list; // lista principala
    list.head = NULL; // initial este goala

    int n, x; // n = numar elemente, x = valoare citita

    printf("Cate elemente are lista? "); 
    scanf("%d", &n); // citim n

    printf("Introdu elementele:\n"); 
    for (int i = 0; i < n; i++) // citim n elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list, x); // inseram la final
    }

    printf("\nLista initiala este:\n"); 
    printList(&list); // afisam lista

    removeDuplicates(&list); // stergem duplicatele

    printf("\nLista dupa stergerea duplicatelor este:\n"); 
    printList(&list); // afisam lista

    return 0; 