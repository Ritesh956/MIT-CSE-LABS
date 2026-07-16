//Write a program in MPI to toggle the character of a given string indexed by the ranks of the process.

#include <mpi.h>
#include <stdio.h>
#include <ctype.h>
#include <string.h>

int main(int argc, char *argv[])
{
    int rank, size;
    char str[] = "HeLLoMPI";
    int len;

    MPI_Init(&argc, &argv);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    len = strlen(str);

    if (rank < len) {
        if (islower(str[rank]))
            str[rank] = toupper(str[rank]);
        else if (isupper(str[rank]))
            str[rank] = tolower(str[rank]);
    }

    MPI_Barrier(MPI_COMM_WORLD);

    if (rank == 0) {
        printf("Toggled String: %s\n", str);
    }

    MPI_Finalize();
    return 0;
}

