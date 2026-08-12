CC=mpicc
CFLAGS=-O2 -Wall

all: hello_gather minmax

hello_gather: hello_gather.c
	$(CC) $(CFLAGS) -o hello_gather hello_gather.c -lm

minmax: minmax.c
	$(CC) $(CFLAGS) -o minmax minmax.c -lm

run: all
	mpiexec -n 4 ./hello_gather
	mpiexec -n 4 ./minmax 1000000

clean:
	rm -f hello_gather minmax *.o a.out
