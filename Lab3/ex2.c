//Realizați algortimul turnului din hanoi recursiv (6 discuri). 

#include <stdio.h>

// Functia recursiva pentru Turnul din Hanoi
void hanoi(int disk, char source, char dest, char aux) 
/*
disk = numărul de discuri care trebuie mutate
source = tija de plecare
dest = tija de destinație
aux = tija auxiliară
*/
{
    if (disk == 1) 
    {
        printf("Muta discul 1 de la %c la %c\n", source, dest);
    } else 
    {
        //de unde, unde si cu ce ajutor
        hanoi(disk - 1, source, aux, dest);
        printf("Muta discul %d de la %c la %c\n", disk, source, dest);
        hanoi(disk - 1, aux, dest, source);
    }
}

int main() 
{
    int n = 6;

    printf("Rezolvarea Turnului din Hanoi pentru %d discuri:\n\n", n);
    hanoi(n, 'A', 'C', 'B');

    return 0;
}