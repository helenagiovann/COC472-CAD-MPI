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
    double *x = NULL, *y = NULL, *z = NULL;
    double *local_x = malloc((size_t)local_n * sizeof(double));
    double *local_y = malloc((size_t)local_n * sizeof(double));
    double *local_z = malloc((size_t)local_n * sizeof(double));
    if (!local_x || !local_y || !local_z) MPI_Abort(MPI_COMM_WORLD, 2);

    if (my_rank == 0) {
        x = malloc((size_t)N * sizeof(double));
        y = malloc((size_t)N * sizeof(double));
        z = malloc((size_t)N * sizeof(double));
        if (!x || !y || !z) MPI_Abort(MPI_COMM_WORLD, 3);
        for (int i = 0; i < N; i++) {
            x[i] = (double)i;
            y[i] = 2.0 * (double)i;
        }
    }

    MPI_Scatter(x, local_n, MPI_DOUBLE, local_x, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Scatter(y, local_n, MPI_DOUBLE, local_y, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    for (int i = 0; i < local_n; i++) local_z[i] = local_x[i] + local_y[i];

    MPI_Gather(local_z, local_n, MPI_DOUBLE, z, local_n, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        double max_err = 0.0;
        for (int i = 0; i < N; i++) {
            double expected = 3.0 * (double)i;
            double err = fabs(z[i] - expected);
            if (err > max_err) max_err = err;
        }
        printf("Vecadd Gather: N = %d, p = %d, max_err = %.3e\n", N, comm_sz, max_err);
    }

    free(local_x); free(local_y); free(local_z);
    free(x); free(y); free(z);
    MPI_Finalize();
    return 0;
}
