#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

static double f(double x) {
    return sin(x);
}

static double trap(double local_a, double local_b, int local_n, double h) {
    double estimate = 0.0;
    if (local_n <= 0) return 0.0;

    estimate = (f(local_a) + f(local_b)) / 2.0;
    for (int i = 1; i <= local_n - 1; i++) {
        double x = local_a + i * h;
        estimate += f(x);
    }
    estimate *= h;
    return estimate;
}

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    double a = 0.0, b = M_PI;
    int n = 10;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    /* Uso:
       mpiexec -n 3 ./mpi_trap_generalized 0 3.141592653589793 10
       mpiexec -n 4 ./mpi_trap_generalized 0 3.141592653589793 10000000
    */
    if (argc >= 4) {
        a = atof(argv[1]);
        b = atof(argv[2]);
        n = atoi(argv[3]);
    }

    double h = (b - a) / n;

    int rem = n % comm_sz;
    int local_n = n / comm_sz + (my_rank < rem ? 1 : 0);
    int offset = my_rank * (n / comm_sz) + (my_rank < rem ? my_rank : rem);
    double local_a = a + offset * h;
    double local_b = local_a + local_n * h;

    MPI_Barrier(MPI_COMM_WORLD);
    double start = MPI_Wtime();

    double local_int = trap(local_a, local_b, local_n, h);
    double total_int = 0.0;

    MPI_Reduce(&local_int, &total_int, 1, MPI_DOUBLE, MPI_SUM, 0, MPI_COMM_WORLD);

    double finish = MPI_Wtime();
    double local_elapsed = finish - start;
    double elapsed = 0.0;
    MPI_Reduce(&local_elapsed, &elapsed, 1, MPI_DOUBLE, MPI_MAX, 0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        printf("p = %d, n = %d, integral = %.15f, erro = %.15e, tempo = %.8f s\n",
               comm_sz, n, total_int, fabs(total_int - 2.0), elapsed);
    }

    MPI_Finalize();
    return 0;
}
