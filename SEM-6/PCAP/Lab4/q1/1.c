#include <stdio.h>
#include <mpi.h>

int factorial(int n)
{
    int fact = 1;
    for (int i = 1; i <= n; i++)
        fact *= i;
    return fact;
}

int main(int argc, char *argv[])
{
    int rank, size;
    int local_fact, scan_result;
    int err, len;
    char err_string[MPI_MAX_ERROR_STRING];

    err = MPI_Init(&argc, &argv);
    if (err != MPI_SUCCESS)
    {
        MPI_Error_string(err, err_string, &len);
        printf("MPI_Init Error: %s\n", err_string);
        MPI_Abort(MPI_COMM_WORLD, err);
    }

    MPI_Comm_set_errhandler(MPI_COMM_WORLD, MPI_ERRORS_RETURN);

    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    local_fact = factorial(rank + 1);

    err = MPI_Scan(&local_fact, &scan_result, 1,
                   MPI_INT, MPI_SUM, MPI_COMM_WORLD);

    if (err != MPI_SUCCESS)
    {
        MPI_Error_string(err, err_string, &len);
        printf("MPI_Scan Error in process %d: %s\n", rank, err_string);
        MPI_Abort(MPI_COMM_WORLD, err);
    }

    if (rank == size - 1)
    {
        printf("Sum of factorials = %d\n", scan_result);
    }

    MPI_Finalize();
    return 0;
}
