CC=mpicc
CFLAGS=-O2 -Wall
NP=4

all: mpi_trap_generalized

mpi_trap_generalized: mpi_trap_generalized.c
	$(CC) $(CFLAGS) -o mpi_trap_generalized mpi_trap_generalized.c -lm

run: all
	mpiexec --use-hwthread-cpus -n 3 ./mpi_trap_generalized 0 3.141592653589793 10

strong: all
	mpiexec --use-hwthread-cpus -n 1 ./mpi_trap_generalized 0 3.141592653589793 10000000
	mpiexec --use-hwthread-cpus -n 2 ./mpi_trap_generalized 0 3.141592653589793 10000000
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 10000000
	mpiexec --use-hwthread-cpus -n 8 ./mpi_trap_generalized 0 3.141592653589793 10000000

convergence: all
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 64
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 256
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 1024
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 4096
	mpiexec --use-hwthread-cpus -n 4 ./mpi_trap_generalized 0 3.141592653589793 16384

clean:
	rm -f mpi_trap_generalized *.o a.out