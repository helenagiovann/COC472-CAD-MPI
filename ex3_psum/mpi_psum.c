#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static double drand01(void) {
    return (double)rand() / (double)RAND_MAX;
}

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    int N = 1000000;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    if (argc >= 2) N = atoi(argv[1]);

    if (N % comm_sz != 0) {
        if (my_rank == 0) fprintf(stderr, "Este exercicio assume N divisivel por p. Use N multiplo de %d.\n", comm_sz);
        MPI_Finalize();
        return 1;
    }

    int local_n = N / comm_sz;
    double* local_v = malloc((size_t)local_n * sizeof(double));
    if (!local_v) {
        fprintf(stderr, "Rank %d: erro de alocacao\n", my_rank);
        MPI_Abort(MPI_COMM_WORLD, 2);
    }

    double serial_sum = 0.0;

    if (my_rank == 0) {
        double* v = malloc((size_t)N * sizeof(double));
        if (!v) MPI_Abort(MPI_COMM_WORLD, 3);
        srand(12345);
        for (int i = 0; i < N; i++) {
            v[i] = drand01();
            serial_sum += v[i];
        }

        for (int i = 0; i < local_n; i++) local_v[i] = v[i];
        for (int dest = 1; dest < comm_sz; dest++) {
            MPI_Send(v + dest * local_n, local_n, MPI_DOUBLE, dest, 0, MPI_COMM_WORLD);
        }
        free(v);
    } else {
        MPI_Recv(local_v, local_n, MPI_DOUBLE, 0, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    double local_sum = 0.0;
    for (int i = 0; i < local_n; i++) local_sum += local_v[i];

    if (my_rank == 0) {
        double parallel_sum = local_sum;
        for (int src = 1; src < comm_sz; src++) {
            double tmp = 0.0;
            MPI_Recv(&tmp, 1, MPI_DOUBLE, src, 1, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
            parallel_sum += tmp;
        }
        double rel_err = fabs(serial_sum - parallel_sum) / fabs(serial_sum);
        printf("N = %d, p = %d\n", N, comm_sz);
        printf("soma serial   = %.17g\n", serial_sum);
        printf("soma paralela = %.17g\n", parallel_sum);
        printf("erro relativo = %.17e\n", rel_err);
    } else {
        MPI_Send(&local_sum, 1, MPI_DOUBLE, 0, 1, MPI_COMM_WORLD);
    }

    free(local_v);
    MPI_Finalize();
    return 0;
}
