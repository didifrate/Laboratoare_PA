//Realizați algoritmul fibonacci recursiv și iterativ (n=30).

#include <stdio.h>

// Functia recursiva pentru calculul termenului Fibonacci
int fibonacci_recursiv(int n) 
{
    if (n <= 1) 
    {
        return n;
    }
    return fibonacci_recursiv(n - 1) + fibonacci_recursiv(n - 2);
}

// Functia iterativa pentru calculul termenului Fibonacci
int fibonacci_iterativ(int n) 
{
    int f0 = 0, f1 = 1, fib;

    if (n == 0) 
    {
        return f0;
    }
    if (n == 1) 
    {
        return f1;
    }

    for (int i = 2; i <= n; i++) 
    {
        fib = f0 + f1;
        f0 = f1;
        f1 = fib;
    }

    return fib;
}

int main() 
{
    int n = 30;
    int rezultat_recursiv, rezultat_iterativ;

    rezultat_recursiv = fibonacci_recursiv(n);
    rezultat_iterativ = fibonacci_iterativ(n);

    printf("Calculul sirului Fibonacci pentru n = %d\n", n);
    printf("Rezultatul obtinut prin metoda recursiva este: %d\n", rezultat_recursiv);
    printf("Rezultatul obtinut prin metoda iterativa este: %d\n", rezultat_iterativ);

    return 0;
}