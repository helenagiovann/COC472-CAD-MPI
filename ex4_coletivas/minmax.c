#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <float.h>
#include <math.h>

static double value_for_i(int i) {
    return sin((double)i) + 0.001 * i;
}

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
    double* local = malloc((size_t)local_n * sizeof(double));
    if (!local) MPI_Abort(MPI_COMM_WORLD, 2);

    double* v = NULL;
    double serial_min = DBL_MAX, serial_max = -DBL_MAX;
    if (my_rank == 0) {
        v = malloc((size_t)N * sizeof(double));
        if (!v) MPI_Abort(MPI_COMM_WORLD, 3);
        for (int i = 0; i < N; i++) {
            v[i] = value_for_i(i);
            if (v[i] < serial_min) serial_min = v[i];
            if (v[i] > serial_max) serial_max = v[i];
        }
    }

    MPI_Scatter(v, local_n, MPI_DOUBLE,
                local, local_n, MPI_DOUBLE,
                0, MPI_COMM_WORLD);

    double local_min = DBL_MAX, local_max = -DBL_MAX;
    for (int i = 0; i < local_n; i++) {
        if (local[i] < local_min) local_min = local[i];
        if (local[i] > local_max) local_max = local[i];
    }

    double global_min = 0.0, global_max = 0.0;
    MPI_Reduce(&local_min, &global_min, 1, MPI_DOUBLE, MPI_MIN, 0, MPI_COMM_WORLD);
    MPI_Reduce(&local_max, &global_max, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        printf("serial min = %.17g, MPI min = %.17g\n", serial_min, global_min);
        printf("serial max = %.17g, MPI max = %.17g\n", serial_max, global_max);
        printf("dif min = %.3e, dif max = %.3e\n", fabs(serial_min-global_min), fabs(serial_max-global_max));
    }

    free(local);
    free(v);
    MPI_Finalize();
    return 0;
}
