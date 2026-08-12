CC=mpicc
CFLAGS=-O2 -Wall

all: student_struct student_three_bcasts

student_struct: student_struct.c
	$(CC) $(CFLAGS) -o student_struct student_struct.c -lm

student_three_bcasts: student_three_bcasts.c
	$(CC) $(CFLAGS) -o student_three_bcasts student_three_bcasts.c -lm

run: all
	mpiexec -n 4 ./student_struct
	mpiexec -n 4 ./student_three_bcasts

clean:
	rm -f student_struct student_three_bcasts *.o a.out
