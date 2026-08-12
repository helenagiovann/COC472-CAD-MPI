CC=mpicc
CFLAGS=-O2 -Wall

all: mpi_vecadd_gather mpi_vecadd_allgather

mpi_vecadd_gather: mpi_vecadd_gather.c
	$(CC) $(CFLAGS) -o mpi_vecadd_gather mpi_vecadd_gather.c -lm

mpi_vecadd_allgather: mpi_vecadd_allgather.c
	$(CC) $(CFLAGS) -o mpi_vecadd_allgather mpi_vecadd_allgather.c -lm

run: all
	mpiexec -n 4 ./mpi_vecadd_gather 1000000
	mpiexec -n 4 ./mpi_vecadd_allgather 1000000

clean:
	rm -f mpi_vecadd_gather mpi_vecadd_allgather *.o a.out
