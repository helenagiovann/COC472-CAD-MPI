CC=mpicc
CFLAGS=-O2 -Wall

all: hello_os hello_ring

hello_os: hello_os.c
	$(CC) $(CFLAGS) -o hello_os hello_os.c -lm

hello_ring: hello_ring.c
	$(CC) $(CFLAGS) -o hello_ring hello_ring.c -lm

run: all
	mpiexec --use-hwthread-cpus -n 8 ./hello_os
	mpiexec --use-hwthread-cpus -n 8 ./hello_ring

clean:
	rm -f hello_os hello_ring *.o a.out
