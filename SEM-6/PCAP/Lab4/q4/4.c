#include <stdio.h>
#include <string.h>
#include <mpi.h>

int main(int argc, char *argv[])
{
    int rank, size, len;
    char word[100];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0)
    {
        printf("Enter the word: ");
        scanf("%s", word);
        len = strlen(word);
    }

    MPI_Bcast(&len, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (size != len)
    {
        if (rank == 0)
            printf("Number of processes must be equal to word length\n");
        MPI_Finalize();
        return 0;
    }

    char ch;
    MPI_Scatter(word, 1, MPI_CHAR,
                &ch, 1, MPI_CHAR,
                0, MPI_COMM_WORLD);

    char local[100];
    int count = rank + 1;

    for (int i = 0; i < count; i++)
        local[i] = ch;
    local[count] = '\0';

    int recvcounts[100], displs[100];
    int total = 0;

    if (rank == 0)
    {
        for (int i = 0; i < size; i++)
        {
            recvcounts[i] = i + 1;
            displs[i] = total;
            total += recvcounts[i];
        }
    }

    char result[500];

    MPI_Gatherv(local, count, MPI_CHAR,
                result, recvcounts, displs,
                MPI_CHAR, 0, MPI_COMM_WORLD);

    if (rank == 0)
    {
        result[total] = '\0';
        printf("Output: %s\n", result);
    }

    MPI_Finalize();
    return 0;
}
