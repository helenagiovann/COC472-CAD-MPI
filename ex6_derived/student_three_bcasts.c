#include <mpi.h>
#include <stdio.h>
#include <string.h>

struct Student {
    char name[50];
    double grade;
    int id;
};

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    struct Student st;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    if (my_rank == 0) {
        strncpy(st.name, "Ada Lovelace", sizeof(st.name));
        st.name[sizeof(st.name)-1] = '\0';
        st.grade = 9.7;
        st.id = 1843;
    }

    MPI_Bcast(st.name, 50, MPI_CHAR, 0, MPI_COMM_WORLD);
    MPI_Bcast(&st.grade, 1, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(&st.id, 1, MPI_INT, 0, MPI_COMM_WORLD);

    printf("Rank %d/%d recebeu: name='%s', grade=%.2f, id=%d\n",
           my_rank, comm_sz, st.name, st.grade, st.id);

    MPI_Finalize();
    return 0;
}
