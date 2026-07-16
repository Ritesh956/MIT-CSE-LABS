#include <mpi.h>
#include <stdio.h>

long long factorial(int n) {
    long long f = 1;
    for (int i = 1; i <= n; i++)
        f *= i;
    return f;
}

int main(int argc, char *argv[]) {
    int rank, size, value;
    long long fact, sum = 0;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        int arr[size];
        printf("Enter %d numbers:\n", size);
        for (int i = 0; i < size; i++)
            scanf("%d", &arr[i]);
        for (int i = 0; i < size; i++)
            MPI_Send(&arr[i], 1, MPI_INT, i, 0, MPI_COMM_WORLD);
    }

    MPI_Recv(&value, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    fact = factorial(value);

    MPI_Send(&fact, 1, MPI_LONG_LONG, 0, 1, MPI_COMM_WORLD);

    if (rank == 0) {
        for (int i = 0; i < size; i++) {
            MPI_Recv(&fact, 1, MPI_LONG_LONG, i, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            sum += fact;
        }
        printf("Sum of factorials = %lld\n", sum);
    }

    MPI_Finalize();
    return 0;
}
