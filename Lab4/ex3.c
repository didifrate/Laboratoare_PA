#include <stdio.h>

int main() 
{
    int v[100], n;
    int i, j;
    int optiune;
    int suma;
    int gasit;

    // Citim numarul de elemente
    printf("Cate elemente are vectorul? ");
    scanf("%d", &n);

    // Citim vectorul
    printf("Introdu elementele vectorului:\n");
    for (i = 0; i < n; i++) 
    {
        scanf("%d", &v[i]);
    }

    // Meniu infinit
    while (1) 
    {
        printf("\n--- MENIU ---\n");
        printf("1. Cauta o pereche de numere\n");
        printf("0. Iesire\n");
        printf("Alege optiunea: ");
        scanf("%d", &optiune);

        // Daca utilizatorul vrea sa iasa
        if (optiune == 0) 
        {
            printf("Programul s-a incheiat.\n");
            break;
        }

        // Daca utilizatorul vrea sa caute o suma
        if (optiune == 1) {
            printf("Introdu numarul cautat: ");
            scanf("%d", &suma);

            gasit = 0;

            // Cautam perechile
            for (i = 0; i < n - 1; i++) 
            {
                for (j = i + 1; j < n; j++) 
                {
                    if (v[i] + v[j] == suma) 
                    {
                        printf("Pereche gasita: %d si %d\n", v[i], v[j]);
                        gasit = 1;
                    }
                }
            }

            // Daca nu s-a gasit nimic
            if (gasit == 0) 
            {
                printf("Nu s-a gasit nicio pereche.\n");
            }
        }
        else 
        {
            printf("Optiune invalida.\n");
        }
    }

    return 0;
}