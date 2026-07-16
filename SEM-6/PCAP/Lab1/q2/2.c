//Write a simple program in MPI to stimulate simple computer. Perform each operation using different process in parallel.

#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int a = 20, b = 10;   // fixed operands

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
        printf("Addition: %d + %d = %d\n", a, b, a + b);

    else if (rank == 1)
        printf("Subtraction: %d - %d = %d\n", a, b, a - b);

    else if (rank == 2)
        printf("Multiplication: %d * %d = %d\n", a, b, a * b);

    else if (rank == 3)
        printf("Division: %d / %d = %d\n", a, b, a / b);

    MPI_Finalize();
    return 0;
}

