#include <mpi.h>
#include <stdio.h>
#include <string.h>
#include <ctype.h>

int is_vowel(char c) {
    c = tolower(c);
    return (c=='a'||c=='e'||c=='i'||c=='o'||c=='u');
}

int main(int argc, char *argv[]) {
    int rank, size, len, chunk;
    int local_count = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    char str[200];

    if (rank == 0) {
        printf("Enter the string:\n");
        scanf("%s", str);
        len = strlen(str);
    }

    MPI_Bcast(&len, 1, MPI_INT, 0, MPI_COMM_WORLD);

    chunk = len / size;
    char local_str[chunk + 1];

    MPI_Scatter(str, chunk, MPI_CHAR, local_str, chunk, MPI_CHAR, 0, MPI_COMM_WORLD);
    local_str[chunk] = '\0';

    for (int i = 0; i < chunk; i++)
        if (isalpha(local_str[i]) && !is_vowel(local_str[i]))
            local_count++;

    int counts[size];
    MPI_Gather(&local_count, 1, MPI_INT, counts, 1, MPI_INT, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        int total = 0;
        printf("Non-vowels counted by each process:\n");
        for (int i = 0; i < size; i++) {
            printf("%d\n", counts[i]);
            total += counts[i];
        }
        printf("Total non-vowels = %d\n", total);
    }

    MPI_Finalize();
    return 0;
}
