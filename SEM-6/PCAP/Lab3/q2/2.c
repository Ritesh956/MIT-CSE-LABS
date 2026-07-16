#include <mpi.h>
#include <stdio.h>

int main(int argc, char *argv[]) {
    int rank, size, M;
    double local_avg, total_avg;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if (rank == 0) {
        printf("Enter value of M:\n");
        scanf("%d", &M);
    }

    MPI_Bcast(&M, 1, MPI_INT, 0, MPI_COMM_WORLD);

    double local_arr[M];

    if (rank == 0) {
        double arr[size * M];
        printf("Enter %d elements:\n", size * M);
        for (int i = 0; i < size * M; i++)
            scanf("%lf", &arr[i]);
        MPI_Scatter(arr, M, MPI_DOUBLE, local_arr, M, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    } else {
        MPI_Scatter(NULL, M, MPI_DOUBLE, local_arr, M, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    }

    double sum = 0;
    for (int i = 0; i < M; i++)
        sum += local_arr[i];

    local_avg = sum / M;

    MPI_Reduce(&local_avg, &total_avg, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    if (rank == 0) {
        total_avg /= size;
        printf("Total average = %lf\n", total_avg);
    }

    MPI_Finalize();
    return 0;
}
