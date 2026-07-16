#include <mpi.h>
#include <stdio.h>
#include <string.h>

int main(int argc, char *argv[]) {
    int rank, size, len, chunk;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char s1[200], s2[200];

    if (rank == 0) {
        printf("Enter string S1:\n");
        scanf("%s", s1);
        printf("Enter string S2:\n");
        scanf("%s", s2);
        len = strlen(s1);
    }

    MPI_Bcast(&len, 1, MPI_INT, 0, MPI_COMM_WORLD);

    chunk = len / size;

    char a[chunk], b[chunk], c[2 * chunk];

    MPI_Scatter(s1, chunk, MPI_CHAR, a, chunk, MPI_CHAR, 0, MPI_COMM_WORLD);
    MPI_Scatter(s2, chunk, MPI_CHAR, b, chunk, MPI_CHAR, 0, MPI_COMM_WORLD);

    for (int i = 0; i < chunk; i++) {
        c[2*i] = a[i];
        c[2*i + 1] = b[i];
    }

    char result[2 * len + 1];
    MPI_Gather(c, 2 * chunk, MPI_CHAR, result, 2 * chunk, MPI_CHAR, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        result[2 * len] = '\0';
        printf("Resultant string:\n");
        printf("%s\n", result);
    }

    MPI_Finalize();
    return 0;
}
