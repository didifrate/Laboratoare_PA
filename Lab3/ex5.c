//Rezolvați Sudoku-ul de la slide-ul anterior  folosind backtracking. 

#include <stdio.h>

#define N 9

void afisare(int sudoku[N][N]) 
{
    int i, j;
    for (i = 0; i < N; i++) 
    {
        for (j = 0; j < N; j++) 
        {
            printf("%d ", sudoku[i][j]);
        }
        printf("\n");
    }
}

int esteBun(int sudoku[N][N], int linie, int coloana, int numar) 
{
    int i, j;

    // verificare pe linie
    for (i = 0; i < N; i++) 
    {
        if (sudoku[linie][i] == numar) 
        {
            return 0;
        }
    }

    // verificare pe coloana
    for (i = 0; i < N; i++) 
    {
        if (sudoku[i][coloana] == numar) 
        {
            return 0;
        }
    }

    // verificare in matricea 3x3
    int startLinie = linie - linie % 3;
    int startColoana = coloana - coloana % 3;

    for (i = startLinie; i < startLinie + 3; i++) 
    {
        for (j = startColoana; j < startColoana + 3; j++) 
        {
            if (sudoku[i][j] == numar) 
            {
                return 0;
            }
        }
    }

    return 1;
}

int rezolvaSudoku(int sudoku[N][N]) 
{
    int linie, coloana, numar;
    int gasit = 0;

    // cauta prima celula goala
    for (linie = 0; linie < N; linie++) 
    {
        for (coloana = 0; coloana < N; coloana++) 
        {
            if (sudoku[linie][coloana] == 0) 
            {
                gasit = 1;
                break;
            }
        }
        if (gasit) 
        {
            break;
        }
    }

    // daca nu mai exista celule goale, sudoku e rezolvat
    if (!gasit) 
    {
        return 1;
    }

    // incearca numerele de la 1 la 9
    for (numar = 1; numar <= 9; numar++) 
    {
        if (esteBun(sudoku, linie, coloana, numar)) 
        {
            sudoku[linie][coloana] = numar;

            if (rezolvaSudoku(sudoku)) // dacă restul Sudoku-ului se poate rezolva
            {
                return 1; //soluția este bună
            }

            // daca nu, reseteaza celula si incearca alt numar
            //bacltracking
            sudoku[linie][coloana] = 0;
        }
    }

    return 0;
}

int main() 
{
    int sudoku[N][N] = 
    {
        {0, 0, 0, 0, 0, 0, 0, 0, 8},
        {1, 8, 0, 0, 0, 2, 3, 0, 0},
        {0, 6, 0, 0, 5, 7, 0, 0, 1},
        {0, 7, 0, 9, 6, 0, 0, 0, 0},
        {0, 9, 0, 7, 0, 4, 0, 1, 0},
        {0, 0, 0, 0, 8, 1, 0, 4, 0},
        {6, 0, 0, 2, 4, 0, 0, 8, 0},
        {0, 0, 4, 5, 0, 0, 0, 9, 3},
        {5, 0, 0, 0, 0, 0, 0, 0, 0}
    };

    if (rezolvaSudoku(sudoku)) 
    {
        printf("Sudoku rezolvat este:\n");
        afisare(sudoku);
    } else 
    {
        printf("Nu exista solutie.\n");
    }

    return 0;
}