#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define MSG_SIZE 120

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    char msg[MSG_SIZE];
    char* all_msgs = NULL;

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    snprintf(msg, MSG_SIZE, "Hello from rank %d of %d", my_rank, comm_sz);

    if (my_rank == 0) {
        all_msgs = malloc((size_t)comm_sz * MSG_SIZE);
        if (!all_msgs) MPI_Abort(MPI_COMM_WORLD, 1);
    }

    MPI_Gather(msg, MSG_SIZE, MPI_CHAR,
               all_msgs, MSG_SIZE, MPI_CHAR,
               0, MPI_COMM_WORLD);

    if (my_rank == 0) {
        for (int r = 0; r < comm_sz; r++) {
            printf("%s\n", all_msgs + r * MSG_SIZE);
        }
        free(all_msgs);
    }

    MPI_Finalize();
    return 0;
}
