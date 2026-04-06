#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 52

/* coada jucatorului 1 */
int q1[MAX], f1 = 0, r1 = -1, n1 = 0;
/* coada jucatorului 2 */
int q2[MAX], f2 = 0, r2 = -1, n2 = 0;
// n1, n2 - numarul de carti din fiecare coada

/* adaugare in coada 1 */
void enqueue1(int x) {
    r1 = (r1 + 1) % MAX;// pentru a face coada circulară
    q1[r1] = x;// adaugă elementul la final
    n1++;// creste numarul de elemente din coada 1
}

/* scoatere din coada 1 */
int dequeue1() {
    int val = q1[f1];// preia elementul din fata cozii 1
    f1 = (f1 + 1) % MAX;// mută front la următorul element
    n1--;// scade numarul de elemente din coada 1
    return val;
}

/* adaugare in coada 2 */
void enqueue2(int x) {
    r2 = (r2 + 1) % MAX;// pentru a face coada circulară
    q2[r2] = x;// adaugă elementul la final
    n2++;// creste numarul de elemente din coada 2
}

/* scoatere din coada 2 */
int dequeue2() {
    int val = q2[f2];// preia elementul din fata cozii 2
    f2 = (f2 + 1) % MAX;// mută front la următorul element
    n2--;// scade numarul de elemente din coada 2
    return val;
}

/* creare pachet */
void crearePachet(int p[]) {
    int k = 0;
    for (int val = 2; val <= 14; val++) {
        for (int i = 0; i < 4; i++) {
            p[k++] = val;// 2-10 pentru cartile numerice, 11-14 pentru J, Q, K, A
        }
    }
}

/* amestecare pachet */
void amesteca(int p[]) {
    for (int i = MAX - 1; i > 0; i--) {
        int j = rand() % (i + 1);// index random între 0 și i
        // interschimbare p[i] cu p[j]
        int aux = p[i];
        p[i] = p[j];
        p[j] = aux;
    }
}

int main() {
    int pachet[MAX];
    int runde = 0;

    srand(time(NULL));

    crearePachet(pachet);
    amesteca(pachet);

    /* impartim cartile */
    for (int i = 0; i < 26; i++) {
        enqueue1(pachet[i]);// primele 26 de carti pentru jucatorul 1
    }

    for (int i = 26; i < 52; i++) {
        enqueue2(pachet[i]);// ultimele 26 de carti pentru jucatorul 2
    }

    /* jocul */
   while (n1 > 0 && n2 > 0 && runde < 1000) {
    // fiecare jucator scoate cate o carte
        int c1 = dequeue1();
        int c2 = dequeue2();
        runde++;

        printf("Runda %d: J1=%d J2=%d\n", runde, c1, c2);
        // comparăm cărțile și le adăugăm înapoi în coada câștigătorului
        if (c1 > c2) {// jucătorul 1 câștigă runda
            enqueue1(c1);
            enqueue1(c2);
            printf("Castiga Jucatorul 1\n");
        } else if (c2 > c1) {// jucătorul 2 câștigă runda
            enqueue2(c1);
            enqueue2(c2);
            printf("Castiga Jucatorul 2\n");
        } else {
            printf("Egalitate, cartile se pierd\n");
        }

        printf("Carti ramase: J1=%d J2=%d\n\n", n1, n2);
    }

    if (n1 == 0 && n2 == 0)// ambele cozi s-au golit în același timp
        printf("Egalitate\n");
    else if (n1 == 0)
        printf("Castigator: Jucatorul 2\n");
    else
        printf("Castigator: Jucatorul 1\n");

    printf("Numar runde: %d\n", runde);

    return 0;
}