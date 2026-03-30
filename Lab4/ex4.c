#include <stdio.h>
#include <string.h>

struct Alergator 
{
    char nume[50];
    float timp;
};

int main() 
{
    struct Alergator a[10], aux;
    int i, j;

    // Citim cei 10 alergatori
    for(i = 0; i < 10; i++) 
    {
        printf("Introdu numele alergatorului %d: ", i + 1);
        scanf("%s", a[i].nume);

        printf("Introdu timpul lui %s: ", a[i].nume);
        scanf("%f", &a[i].timp);
    }

    // Sortare crescatoare dupa timp
    for(i = 0; i < 9; i++) 
    {
        for(j = i + 1; j < 10; j++) 
        {
            if(a[i].timp > a[j].timp) 
            {
                aux = a[i];
                a[i] = a[j];
                a[j] = aux;
            }
        }
    }

    // Afisam clasamentul
    printf("\nClasament final:\n");
    for(i = 0; i < 10; i++)
    {
        printf("Locul %d: %s\n", i + 1, a[i].nume);
    }

    return 0;
}