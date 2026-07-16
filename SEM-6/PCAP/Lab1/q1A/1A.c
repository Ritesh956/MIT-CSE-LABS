//Write a simple MPI program to find out the pow(x,rank) for all the processes where 'x' is the integer constant and rank is the rank of the process.

#include <mpi.h>
#include <stdio.h>
#include <math.h>

int main(int argc, char *argv[])
{
    int rank, size;
    int x = 2;   
    double result;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    result = pow(x, rank);

    printf("Process %d of %d: %d^%d = %.0f\n",
           rank, size, x, rank, result);

    MPI_Finalize();
    return 0;
}


