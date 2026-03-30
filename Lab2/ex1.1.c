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

// functia primeste un numar si creeaza un nod nou cu acea valoare
struct Node* createNode(int value) // creeaza si returneaza un nod
{
    if (used >= 100) // daca nu mai avem spatiu
    {
        printf("Nu mai este spatiu pentru noduri.\n"); // mesaj de eroare
        return NULL; // intoarcem NULL
    }

    nodes[used].data = value; // punem valoarea in nodul curent
    nodes[used].next = NULL; // urmatorul este NULL
    used++; // evidentiem ca am folosit inca un nod
    return &nodes[used - 1]; // returnam adresa nodului tocmai creat
}

// functia calculeaza si returneaza numarul de elemente din lista
int lengthList(struct List* list) // calculeaza lungimea listei
{
    int count = 0; // contor elemente
    struct Node* current = list->head; // pornim de la cap

    while (current != NULL) // parcurgem lista
    {
        count++; // incrementam numarul de elemente
        current = current->next; // mergem la urmatorul nod
    }

    return count; // returnam lungimea
}

// functia adauga un element nou la finalul listei
void insertEnd(struct List* list, int value) // inserare la final
{
    struct Node* newNode = createNode(value); // cream nodul
    if (newNode == NULL) // daca nu s-a putut crea nodul
    {
        return; // iesim
    }

    if (list->head == NULL) // lista goala
    {
        list->head = newNode; // nodul nou devine primul
        return; // iesim
    }

    struct Node* current = list->head; // incepem de la cap
    while (current->next != NULL) // parcurgem pana la ultimul nod
    {
        current = current->next; // avansam
    }

    current->next = newNode; // legam nodul la final
}

// functia adauga un element nou la inceputul listei
void insertBeginning(struct List* list, int value) // inserare la inceput
{
    struct Node* newNode = createNode(value); // cream nodul
    if (newNode == NULL) // daca nu s-a putut crea nodul
    {
        return; // iesim
    }

    newNode->next = list->head; // legam noul nod la vechiul cap
    list->head = newNode; // actualizam capul
}

// functia adauga un element nou exact la mijlocul listei
void insertMiddle(struct List* list, int value) // inserare la mijloc
{
    int len = lengthList(list); // lungimea listei
    int mid = len / 2; // pozitia mijlocului

    if (mid == 0) // daca lista are 0 sau 1 element
    {
        insertBeginning(list, value); // inserare la inceput
        return; // iesim
    }

    struct Node* newNode = createNode(value); // cream nodul
    if (newNode == NULL) // daca nu s-a putut crea
    {
        return; // iesim
    }

    struct Node* current = list->head; // pornim de la cap
    int i; // contor pentru pozitie

    for (i = 0; i < mid - 1; i++) // mergem pana inainte de mijloc
    {
        current = current->next; // avansam
    }

    newNode->next = current->next; // legam noul nod
    current->next = newNode; // inseram nodul
}

// functia sterge primul element din lista care are valoarea data
void deleteValue(struct List* list, int value) // stergere dupa valoare
{
    if (list->head == NULL) // lista goala
    {
        printf("Lista este goala.\n"); // mesaj
        return; // iesim
    }

    struct Node* current = list->head; // nod curent
    struct Node* previous = NULL; // nod anterior

    while (current != NULL && current->data != value) // cautam valoarea
    {
        previous = current; // mutam anteriorul
        current = current->next; // avansam
    }

    if (current == NULL) // nu am gasit valoarea
    {
        printf("Elementul %d nu exista in lista.\n", value); // mesaj
        return; // iesim
    }

    if (previous == NULL) // stergem primul nod
    {
        list->head = current->next; // mutam capul
    }
    else
    {
        previous->next = current->next; // sarim peste nod
    }

    printf("Elementul %d a fost sters.\n", value); // mesaj
}

// functia cauta o valoare in lista si afiseaza pozitia daca o gaseste
void searchValue(struct List* list, int value) // cautare dupa valoare
{
    struct Node* current = list->head; // pornim de la cap
    int pos = 0; // pozitia curenta

    while (current != NULL) // parcurgem lista
    {
        if (current->data == value) // am gasit valoarea
        {
            printf("Elementul %d a fost gasit la pozitia %d.\n", value, pos); // mesaj
            return; // iesim
        }

        current = current->next; // avansam
        pos++; // incrementam pozitia
    }

    printf("Elementul %d nu a fost gasit.\n", value); // mesaj
}

// functia afiseaza toate elementele listei folosind sageti intre ele
void printList(struct List* list) // afisare lista
{
    struct Node* current = list->head; // pornim de la cap

    if (current == NULL) // lista goala
    {
        printf("Lista este goala.\n"); // mesaj
        return; // iesim
    }

    while (current != NULL) // parcurgem lista
    {
        printf("%d", current->data); // afisam valoarea
        if (current->next != NULL) // daca mai exista noduri
        {
            printf(" -> "); // afisam sageata
        }
        current = current->next; // trecem la urmatorul
    }

    printf("\n"); // linie noua
}

// functia sorteaza lista in ordine crescatoare
void sortList(struct List* list) // sortare crescatoare (selection sort)
{
    if (list->head == NULL) // lista goala
    {
        return; // iesim
    }

    struct Node* current; // nod curent
    struct Node* nextNode; // nod pentru comparare
    int temp; // variabila pentru swap

    for (current = list->head; current != NULL; current = current->next) // parcurgem lista
    {
        for (nextNode = current->next; nextNode != NULL; nextNode = nextNode->next) // comparam cu restul
        {
            if (current->data > nextNode->data) // daca sunt in ordine gresita
            {
                temp = current->data; // salvam valoarea
                current->data = nextNode->data; // swap
                nextNode->data = temp; // finalizam swap
            }
        }
    }
}

// functia inverseaza ordinea elementelor din lista
void reverseList(struct List* list) // inversare lista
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

// functia principala creeaza lista si testeaza toate operatiile cerute
int main() // punctul de intrare in program
{
    struct List list; // lista principala
    list.head = NULL; // initial este goala

    int x; // valoare citita
    int i; // contor

    printf("=== 1. CREARE LISTA CU 10 ELEMENTE ===\n"); 
    printf("Introdu 10 elemente pentru lista:\n"); 

    for (i = 0; i < 10; i++) // citim 10 elemente
    {
        scanf("%d", &x); // citim valoarea
        insertEnd(&list, x); // inseram la final
    }

    printf("Lista initiala este:\n"); 
    printList(&list); // afisam lista

    printf("\n=== 2. INSERARE LA INCEPUT ===\n"); 
    printf("Introdu un element pentru inserare la inceput: "); 
    scanf("%d", &x); // citim valoarea
    insertBeginning(&list, x); // inseram la inceput

    printf("Lista dupa inserarea la inceput:\n"); 
    printList(&list); // afisam lista

    printf("\n=== 3. INSERARE LA MIJLOC ===\n"); 
    printf("Introdu un element pentru inserare la mijloc: "); 
    scanf("%d", &x); // citim valoarea
    insertMiddle(&list, x); // inseram la mijloc

    printf("Lista dupa inserarea la mijloc:\n"); 
    printList(&list); // afisam lista

    printf("\n=== 4. INSERARE LA FINAL ===\n"); 
    printf("Introdu un element pentru inserare la final: "); 
    scanf("%d", &x); // citim valoarea
    insertEnd(&list, x); // inseram la final

    printf("Lista dupa inserarea la final:\n");
    printList(&list); // afisam lista

    printf("\n=== 5. STERGERE ELEMENT ===\n"); 
    printf("Introdu valoarea pe care vrei sa o stergi: "); 
    scanf("%d", &x); // citim valoarea
    deleteValue(&list, x); // stergem valoarea

    printf("Lista dupa stergere:\n"); 
    printList(&list); // afisam lista

    printf("\n=== 6. CAUTARE ELEMENT ===\n"); 
    printf("Introdu valoarea pe care vrei sa o cauti: "); 
    scanf("%d", &x); // citim valoarea
    searchValue(&list, x); // cautam valoarea

    printf("\n=== 7. SORTARE LISTA ===\n"); 
    sortList(&list); // sortam lista
    printf("Lista sortata crescator este:\n"); 
    printList(&list); // afisam lista

    printf("\n=== 8. INVERSARE LISTA ===\n"); 
    reverseList(&list); // inversam lista
    printf("Lista inversata este:\n"); 
    printList(&list); // afisam lista

    return 0; 
}