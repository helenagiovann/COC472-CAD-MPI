#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    int N = 1000000;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    if (argc >= 2) N = atoi(argv[1]);
    if (N % comm_sz != 0) {
        if (my_rank == 0) fprintf(stderr, "Use N divisivel por p.\n");
        MPI_Finalize();
        return 1;
    }

    int local_n = N / comm_sz;
    double *x = NULL, *y = NULL;
    double *local_x = malloc((size_t)local_n * sizeof(double));
    double *local_y = malloc((size_t)local_n * sizeof(double));
    double *local_z = malloc((size_t)local_n * sizeof(double));
    double *z_all = malloc((size_t)N * sizeof(double));
    if (!local_x || !local_y || !local_z || !z_all) MPI_Abort(MPI_COMM_WORLD, 2);

    if (my_rank == 0) {
        x = malloc((size_t)N * sizeof(double));
        y = malloc((size_t)N * sizeof(double));
        if (!x || !y) MPI_Abort(MPI_COMM_WORLD, 3);
        for (int i = 0; i < N; i++) {
            x[i] = (double)i;
            y[i] = 2.0 * (double)i;
        }
    }

    MPI_Scatter(x, local_n, MPI_DOUBLE, local_x, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(y, local_n, MPI_DOUBLE, local_y, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    for (int i = 0; i < local_n; i++) local_z[i] = local_x[i] + local_y[i];

    MPI_Allgather(local_z, local_n, MPI_DOUBLE, z_all, local_n, MPI_DOUBLE, MPI_COMM_WORLD);

    double local_max_err = 0.0;
    for (int i = 0; i < N; i++) {
        double expected = 3.0 * (double)i;
        double err = fabs(z_all[i] - expected);
        if (err > local_max_err) local_max_err = err;
    }

    double global_max_err = 0.0;
    MPI_Reduce(&local_max_err, &global_max_err, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        printf("Vecadd Allgather: N = %d, p = %d, global_max_err = %.3e\n", N, comm_sz, global_max_err);
        printf("Todos os ranks terminam com o vetor z completo.\n");
    }

    free(local_x); free(local_y); free(local_z); free(z_all);
    free(x); free(y);
    MPI_Finalize();
    return 0;
}
