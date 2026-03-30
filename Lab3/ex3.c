//Realizați un program de afișare a unui vector folosind un algoritm recursiv.

#include <stdio.h>

void afisareVectorRecursiv(int v[], int n) 
{
    if (n == 0) 
    {
        return;
    }

    afisareVectorRecursiv(v, n - 1);
    printf("%d ", v[n - 1]);
}

int main() 
{
    int v[100], n, i;

    printf("Introduceti numarul de elemente: ");
    scanf("%d", &n);

    printf("Introduceti elementele vectorului:\n");
    for (i = 0; i < n; i++) 
    {
        scanf("%d", &v[i]);
    }

    printf("Elementele vectorului sunt: ");
    afisareVectorRecursiv(v, n);

    return 0;
}