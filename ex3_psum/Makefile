CC=mpicc
CFLAGS=-O2 -Wall

all: mpi_psum

mpi_psum: mpi_psum.c
	$(CC) $(CFLAGS) -o mpi_psum mpi_psum.c -lm

run: all
	mpiexec -n 4 ./mpi_psum 1000000

clean:
	rm -f mpi_psum *.o a.out
