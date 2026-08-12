#include <mpi.h>
#include <stdio.h>
#include <stddef.h>
#include <string.h>

struct Student {
    char name[50];
    double grade;
    int id;
};

static MPI_Datatype create_student_type(void) {
    MPI_Datatype student_type;
    int block_lengths[3] = {50, 1, 1};
    MPI_Aint displacements[3];
    MPI_Datatype types[3] = {MPI_CHAR, MPI_DOUBLE, MPI_INT};

    displacements[0] = offsetof(struct Student, name);
    displacements[1] = offsetof(struct Student, grade);
    displacements[2] = offsetof(struct Student, id);

    MPI_Type_create_struct(3, block_lengths, displacements, types, &student_type);
    MPI_Type_commit(&student_type);
    return student_type;
}

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    struct Student st;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    MPI_Datatype student_type = create_student_type();

    if (my_rank == 0) {
        strncpy(st.name, "Ada Lovelace", sizeof(st.name));
        st.name[sizeof(st.name)-1] = '\0';
        st.grade = 9.7;
        st.id = 1843;
    }

    MPI_Bcast(&st, 1, student_type, 0, MPI_COMM_WORLD);

    printf("Rank %d/%d recebeu: name='%s', grade=%.2f, id=%d\n",
           my_rank, comm_sz, st.name, st.grade, st.id);

    MPI_Type_free(&student_type);
    MPI_Finalize();
    return 0;
}
