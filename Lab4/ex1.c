#include <stdio.h>

#define N 10

// Afiseaza elementele unui vector de int.
void afisareInt(int v[], int n) 
{
    for (int i = 0; i < n; i++) printf("%d ", v[i]);
    printf("\n");
}

// Afiseaza elementele unui vector de double.
void afisareDouble(double v[], int n) 
{
    for (int i = 0; i < n; i++) printf("%.6lf ", v[i]);
    printf("\n");
}

// Afiseaza elementele unui vector de char.
void afisareChar(char v[], int n) 
{
    for (int i = 0; i < n; i++) printf("%c ", v[i]);
    printf("\n");
}

//int

// Sorteaza un vector de int cu Bubble Sort. Complexitate: O(n^2).
void bubbleInt(int v[], int n) 
{
    int i, j, aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) 
            {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
}

// Sorteaza un vector de int cu Insertion Sort. Complexitate: O(n^2).
void insertionInt(int v[], int n) 
{
    int i, j, key;//key = elementul pe care vrem să-l 
    //punem la locul lui corect
    for (i = 1; i < n; i++) 
    {
        key = v[i];
        j = i - 1;//elementul din stanga lui key
        while (j >= 0 && v[j] > key) 
        {
            v[j + 1] = v[j];//mut elementul mai mare cu o poziție la dreapta
            j--;
        }
        v[j + 1] = key;//punem key în poziția corectă
    }
}

// Sorteaza un vector de int cu Selection Sort. Complexitate: O(n^2).
void selectionInt(int v[], int n) 
{
    int i, j, min, aux;
    for (i = 0; i < n - 1; i++) 
    {
        min = i;
        for (j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
    }
}

// ia două bucăți deja sortate și le unește într-una singură, tot sortată
void mergeInt(int v[], int st, int mij, int dr) 
{
    int temp[N];
    int i = st, j = mij + 1, k = 0;

    while (i <= mij && j <= dr) 
    {
        if (v[i] < v[j]) temp[k++] = v[i++];
        else temp[k++] = v[j++];
    }
    //dacă au rămas elemente
    while (i <= mij) temp[k++] = v[i++];
    while (j <= dr) temp[k++] = v[j++];

    // copiem inapoi in vectorul original
    for (i = st, k = 0; i <= dr; i++, k++) 
        v[i] = temp[k];
}

// împarte vectorul în bucăți mai mici
void mergeSortInt(int v[], int st, int dr) 
{
    if (st < dr) 
    {
        int mij = (st + dr) / 2;
        mergeSortInt(v, st, mij);//sorteaza prima jumatate
        mergeSortInt(v, mij + 1, dr);//sprteaza a doua jumatate
        mergeInt(v, st, mij, dr);//uneste cele doua jumatati sortate
    }
}

/* Partitioneaza vectorul de int pentru Quick Sort.
alege un pivot (de obicei ultimul element) și rearanjează vectorul 
astfel încât toate elementele mai mici decât pivotul să fie în stânga lui,
iar cele mai mari să fie în dreapta lui. Returnează poziția finală a pivotului. */
int partitionInt(int v[], int st, int dr) 
{
    int pivot = v[dr];
    int i = st - 1, aux;

    for (int j = st; j < dr; j++) 
    {
        if (v[j] < pivot) 
        {
            i++;
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
        }
    }

    aux = v[i + 1];
    v[i + 1] = v[dr];
    v[dr] = aux;

    return i + 1;
}

// Sorteaza recursiv un vector de int cu Quick Sort. Complexitate: O(n log n).
void quickSortInt(int v[], int st, int dr) 
{
    if (st < dr) 
    {
        int p = partitionInt(v, st, dr);//pune un pivot la locul lui corect
        quickSortInt(v, st, p - 1);//sorteaza partea stanga a pivotului
        quickSortInt(v, p + 1, dr);//sorteaza partea dreapta a pivotului    
    }
}

//double

// Sorteaza un vector de double cu Bubble Sort. Complexitate: O(n^2).
void bubbleDouble(double v[], int n) 
{
    int i, j;
    double aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) 
            {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
}

// Sorteaza un vector de double cu Insertion Sort. Complexitate: O(n^2).
void insertionDouble(double v[], int n) 
{
    int i, j;
    double key;
    for (i = 1; i < n; i++) 
    {
        key = v[i];
        j = i - 1;
        while (j >= 0 && v[j] > key) 
        {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

// Sorteaza un vector de double cu Selection Sort. Complexitate: O(n^2).
void selectionDouble(double v[], int n) 
{
    int i, j, min;
    double aux;
    for (i = 0; i < n - 1; i++) 
    {
        min = i;
        for (j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
    }
}

// Interclaseaza doua sub-secvente sortate (double) in merge sort.
void mergeDouble(double v[], int st, int mij, int dr) 
{
    double temp[N];
    int i = st, j = mij + 1, k = 0;

    while (i <= mij && j <= dr) 
    {
        if (v[i] < v[j]) temp[k++] = v[i++];
        else temp[k++] = v[j++];
    }

    while (i <= mij) temp[k++] = v[i++];
    while (j <= dr) temp[k++] = v[j++];

    for (i = st, k = 0; i <= dr; i++, k++) v[i] = temp[k];
}

// Sorteaza recursiv un vector de double cu Merge Sort. Complexitate: O(n log n).
void mergeSortDouble(double v[], int st, int dr) 
{
    if (st < dr) 
    {
        int mij = (st + dr) / 2;
        mergeSortDouble(v, st, mij);
        mergeSortDouble(v, mij + 1, dr);
        mergeDouble(v, st, mij, dr);
    }
}

// Partitioneaza vectorul de double pentru Quick Sort.
int partitionDouble(double v[], int st, int dr) 
{
    double pivot = v[dr], aux;
    int i = st - 1;

    for (int j = st; j < dr; j++) 
    {
        if (v[j] < pivot) 
        {
            i++;
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
        }
    }

    aux = v[i + 1];
    v[i + 1] = v[dr];
    v[dr] = aux;

    return i + 1;
}

// Sorteaza recursiv un vector de double cu Quick Sort. Complexitate: O(n log n).
void quickSortDouble(double v[], int st, int dr) 
{
    if (st < dr) 
    {
        int p = partitionDouble(v, st, dr);
        quickSortDouble(v, st, p - 1);
        quickSortDouble(v, p + 1, dr);
    }
}

//char

// Sorteaza un vector de char cu Bubble Sort. Complexitate: O(n^2).
void bubbleChar(char v[], int n) 
{
    int i, j;
    char aux;
    for (i = 0; i < n - 1; i++)
        for (j = 0; j < n - i - 1; j++)
            if (v[j] > v[j + 1]) 
            {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
}

// Sorteaza un vector de char cu Insertion Sort. Complexitate: O(n^2).
void insertionChar(char v[], int n) 
{
    int i, j;
    char key;
    for (i = 1; i < n; i++) 
    {
        key = v[i];
        j = i - 1;
        while (j >= 0 && v[j] > key) 
        {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = key;
    }
}

// Sorteaza un vector de char cu Selection Sort. Complexitate: O(n^2).
void selectionChar(char v[], int n) 
{
    int i, j, min;
    char aux;
    for (i = 0; i < n - 1; i++) 
    {
        min = i;
        for (j = i + 1; j < n; j++)
            if (v[j] < v[min]) min = j;
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
    }
}

// Interclaseaza doua sub-secvente sortate (char) in merge sort.
void mergeChar(char v[], int st, int mij, int dr) 
{
    char temp[N];
    int i = st, j = mij + 1, k = 0;

    while (i <= mij && j <= dr) {
        if (v[i] < v[j]) temp[k++] = v[i++];
        else temp[k++] = v[j++];
    }

    while (i <= mij) temp[k++] = v[i++];
    while (j <= dr) temp[k++] = v[j++];

    for (i = st, k = 0; i <= dr; i++, k++) v[i] = temp[k];
}

// Sorteaza recursiv un vector de char cu Merge Sort. Complexitate: O(n log n).
void mergeSortChar(char v[], int st, int dr) 
{
    if (st < dr) 
    {
        int mij = (st + dr) / 2;
        mergeSortChar(v, st, mij);
        mergeSortChar(v, mij + 1, dr);
        mergeChar(v, st, mij, dr);
    }
}

// Partitioneaza vectorul de char pentru Quick Sort.
int partitionChar(char v[], int st, int dr) 
{
    char pivot = v[dr], aux;
    int i = st - 1;

    for (int j = st; j < dr; j++) 
    {
        if (v[j] < pivot) 
        {
            i++;
            aux = v[i];
            v[i] = v[j];
            v[j] = aux;
        }
    }

    aux = v[i + 1];
    v[i + 1] = v[dr];
    v[dr] = aux;

    return i + 1;
}

// Sorteaza recursiv un vector de char cu Quick Sort. Complexitate: O(n log n).
void quickSortChar(char v[], int st, int dr) 
{
    if (st < dr) 
    {
        int p = partitionChar(v, st, dr);
        quickSortChar(v, st, p - 1);
        quickSortChar(v, p + 1, dr);
    }
}

// Initializeaza datele, sorteaza si afiseaza rezultatele.
int main() 
{
    int b1[N] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};
    int i1[N] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};
    int s1[N] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};
    int m1[N] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};
    int q1[N] = {-47, 46, -91, -64, 100, 92, -20, 83, -12, 10};

    double b2[N] = {90.675, -60.980, 86.10, 4.99, 30.2682854, -29.178584028, -86.58683, -51.1535, -76.40793, 32.169};
    double i2[N] = {90.675, -60.980, 86.10, 4.99, 30.2682854, -29.178584028, -86.58683, -51.1535, -76.40793, 32.169};
    double s2[N] = {90.675, -60.980, 86.10, 4.99, 30.2682854, -29.178584028, -86.58683, -51.1535, -76.40793, 32.169};
    double m2[N] = {90.675, -60.980, 86.10, 4.99, 30.2682854, -29.178584028, -86.58683, -51.1535, -76.40793, 32.169};
    double q2[N] = {90.675, -60.980, 86.10, 4.99, 30.2682854, -29.178584028, -86.58683, -51.1535, -76.40793, 32.169};

    char b3[N] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};
    char i3[N] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};
    char s3[N] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};
    char m3[N] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};
    char q3[N] = {'C', 'Y', 'E', 'B', 'D', 'W', 'a', 'O', 's', 'Y'};

    bubbleInt(b1, N);
    insertionInt(i1, N);
    selectionInt(s1, N);
    mergeSortInt(m1, 0, N - 1);
    quickSortInt(q1, 0, N - 1);

    bubbleDouble(b2, N);
    insertionDouble(i2, N);
    selectionDouble(s2, N);
    mergeSortDouble(m2, 0, N - 1);
    quickSortDouble(q2, 0, N - 1);

    bubbleChar(b3, N);
    insertionChar(i3, N);
    selectionChar(s3, N);
    mergeSortChar(m3, 0, N - 1);
    quickSortChar(q3, 0, N - 1);

    printf("VECTOR INT:\n");
    printf("Bubble:    "); afisareInt(b1, N);
    printf("Insertion: "); afisareInt(i1, N);
    printf("Selection: "); afisareInt(s1, N);
    printf("Merge:     "); afisareInt(m1, N);
    printf("Quick:     "); afisareInt(q1, N);

    printf("\nVECTOR DOUBLE:\n");
    printf("Bubble:    "); afisareDouble(b2, N);
    printf("Insertion: "); afisareDouble(i2, N);
    printf("Selection: "); afisareDouble(s2, N);
    printf("Merge:     "); afisareDouble(m2, N);
    printf("Quick:     "); afisareDouble(q2, N);

    printf("\nVECTOR CHAR:\n");
    printf("Bubble:    "); afisareChar(b3, N);
    printf("Insertion: "); afisareChar(i3, N);
    printf("Selection: "); afisareChar(s3, N);
    printf("Merge:     "); afisareChar(m3, N);
    printf("Quick:     "); afisareChar(q3, N);

    return 0;
}