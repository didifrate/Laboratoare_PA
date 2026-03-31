#include <stdio.h>
#include <string.h>
// typedef creeaza un nume nou (alias) pentru tipul structurii
typedef struct 
{
    char nume[64];
    char prenume[64];
    char oras[64];
    char liceu[64];
    char hobbyuri[10][64];
    int hobbyCount;
} Persoana;
void sorteaza_hobbyuri(Persoana *p) {
    // Sortare alfabetica simpla (bubble/selection) pentru hobby-uri
    for (int i = 0; i < p->hobbyCount - 1; i++) 
    {
        for (int j = i + 1; j < p->hobbyCount; j++) 
        {
            if (strcmp(p->hobbyuri[i], p->hobbyuri[j]) > 0) 
            {
                // Schimba elementele cand sunt in ordine gresita
                char tmp[64];
                strcpy(tmp, p->hobbyuri[i]);
                strcpy(p->hobbyuri[i], p->hobbyuri[j]);
                strcpy(p->hobbyuri[j], tmp);
            }
        }
    }
}
void afiseaza_persoana(const Persoana *p) 
{
    // Afiseaza toate campurile structurii
    printf("Nume: %s\n", p->nume);
    printf("Prenume: %s\n", p->prenume);
    printf("Oras: %s\n", p->oras);
    printf("Liceu: %s\n", p->liceu);
    printf("Hobby-uri (%d):\n", p->hobbyCount);
    for (int i = 0; i < p->hobbyCount; i++) 
    {
        printf("  - %s\n", p->hobbyuri[i]);
    }
}
int main() 
{
    // Date de exemplu pentru testare
    Persoana p = 
    {
        "Caldararu",
        "Diana Ioana",
        "Campina",
        "Universitatea Nationala de Stiinta si Tehnologie Politehnica",
        {"gatit", "citit", "calatorit", "cantat"},
        4
    };
    printf("Date inainte de sortare:\n");
    afiseaza_persoana(&p);
    sorteaza_hobbyuri(&p);
    printf("\nDate dupa sortare hobby-uri:\n");
    afiseaza_persoana(&p);
    return 0;
}
