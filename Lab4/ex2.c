#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define N 10000

void bubbleSort(int v[], int n) 
{
    int i, j, aux;
    for (i = 0; i < n - 1; i++) 
    {
        for (j = 0; j < n - i - 1; j++) 
        {
            if (v[j] > v[j + 1]) 
            {
                aux = v[j];
                v[j] = v[j + 1];
                v[j + 1] = aux;
            }
        }
    }
}

void insertionSort(int v[], int n) 
{
    int i, j, key;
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

void selectionSort(int v[], int n) 
{
    int i, j, min, aux;
    for (i = 0; i < n - 1; i++) 
    {
        min = i;
        for (j = i + 1; j < n; j++) 
        {
            if (v[j] < v[min]) 
            {
                min = j;
            }
        }
        aux = v[i];
        v[i] = v[min];
        v[min] = aux;
    }
}

void interclasare(int v[], int st, int mij, int dr) 
{
    int temp[N];
    int i = st, j = mij + 1, k = 0;

    while (i <= mij && j <= dr) 
    {
        if (v[i] < v[j])
            temp[k++] = v[i++];
        else
            temp[k++] = v[j++];
    }

    while (i <= mij)
        temp[k++] = v[i++];

    while (j <= dr)
        temp[k++] = v[j++];

    for (i = st, k = 0; i <= dr; i++, k++)
        v[i] = temp[k];
}

void mergeSort(int v[], int st, int dr) 
{
    if (st < dr) 
    {
        int mij = (st + dr) / 2;
        mergeSort(v, st, mij);
        mergeSort(v, mij + 1, dr);
        interclasare(v, st, mij, dr);
    }
}

int partitionare(int v[], int st, int dr) 
{
    int pivot = v[dr];
    int i = st - 1, j, aux;

    for (j = st; j < dr; j++) 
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

void quickSort(int v[], int st, int dr) {
    if (st < dr) 
    {
        int p = partitionare(v, st, dr);
        quickSort(v, st, p - 1);
        quickSort(v, p + 1, dr);
    }
}

int main() 
{
    int bubble[N], insertion[N], selection[N], merge[N], quick[N];
    int i, x;

    srand(time(NULL));

    for (i = 0; i < N; i++) 
    {
        x = rand() % 100000;  
        bubble[i] = x;
        insertion[i] = x;
        selection[i] = x;
        merge[i] = x;
        quick[i] = x;
    }

    clock_t start, finish;
    double tBubble, tInsertion, tSelection, tMerge, tQuick;

    start = clock();
    bubbleSort(bubble, N);
    finish = clock();
    tBubble = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    insertionSort(insertion, N);
    finish = clock();
    tInsertion = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    selectionSort(selection, N);
    finish = clock();
    tSelection = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    mergeSort(merge, 0, N - 1);
    finish = clock();
    tMerge = (double)(finish - start) / CLOCKS_PER_SEC;

    start = clock();
    quickSort(quick, 0, N - 1);
    finish = clock();
    tQuick = (double)(finish - start) / CLOCKS_PER_SEC;

    printf("Timp Bubble Sort   = %.6f secunde\n", tBubble);
    printf("Timp Insertion Sort= %.6f secunde\n", tInsertion);
    printf("Timp Selection Sort= %.6f secunde\n", tSelection);
    printf("Timp Merge Sort    = %.6f secunde\n", tMerge);
    printf("Timp Quick Sort    = %.6f secunde\n", tQuick);

    double minim = tBubble;
    char algoritm[30] = "Bubble Sort";

    if (tInsertion < minim) 
    {
        minim = tInsertion;
        sprintf(algoritm, "Insertion Sort");
    }

    if (tSelection < minim) 
    {
        minim = tSelection;
        sprintf(algoritm, "Selection Sort");
    }

    if (tMerge < minim) 
    {
        minim = tMerge;
        sprintf(algoritm, "Merge Sort");
    }

    if (tQuick < minim) 
    {
        minim = tQuick;
        sprintf(algoritm, "Quick Sort");
    }

    printf("\nCel mai performant algoritm a fost: %s\n", algoritm);
    printf("Timp minim: %.6f secunde\n", minim);

    return 0;
}