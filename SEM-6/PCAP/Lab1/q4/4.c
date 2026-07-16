//Write a program in MPI where even rank process prints factorial of the rank and odd rank process prints ranks fibonacci number.

#include <mpi.h>
#include <stdio.h>

/* Function to calculate factorial */
long long factorial(int n) {
    long long fact = 1;
    for (int i = 1; i <= n; i++)
        fact *= i;
    return fact;
}

/* Function to calculate Fibonacci */
long long fibonacci(int n) {
    if (n == 0) return 0;
    if (n == 1) return 1;

    long long a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main(int argc, char *argv[])
{
    int rank, size;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank % 2 == 0) {
        printf("Process %d (Even): Factorial(%d) = %lld\n",
               rank, rank, factorial(rank));
    } else {
        printf("Process %d (Odd): Fibonacci(%d) = %lld\n",
               rank, rank, fibonacci(rank));
    }

    MPI_Finalize();
    return 0;
}

