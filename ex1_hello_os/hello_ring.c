#include <mpi.h>
#include <stdio.h>
#include <string.h>

#define MSG_SIZE 160

int main(int argc, char** argv) {
    int my_rank, comm_sz;
    char send_msg[MSG_SIZE];
    char recv_msg[MSG_SIZE];

    MPI_Init(&argc, &argv);
    MPI_Comm_rank(MPI_COMM_WORLD, &my_rank);
    MPI_Comm_size(MPI_COMM_WORLD, &comm_sz);

    int dest = (my_rank + 1) % comm_sz;
    int src  = (my_rank - 1 + comm_sz) % comm_sz;

    snprintf(send_msg, MSG_SIZE,
             "Saudacao do rank %d para o rank %d",
             my_rank, dest);

    MPI_Sendrecv(send_msg, MSG_SIZE, MPI_CHAR, dest, 0,
                 recv_msg, MSG_SIZE, MPI_CHAR, src, 0,
                 MPI_COMM_WORLD, MPI_STATUS_IGNORE);

    if (my_rank == 0) {
        printf("Rank %d recebeu: %s\n", my_rank, recv_msg);

        for (int r = 1; r < comm_sz; r++) {
            char buffer[MSG_SIZE];

            MPI_Recv(buffer, MSG_SIZE, MPI_CHAR, r, 1,
                     MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            printf("Rank %d recebeu: %s\n", r, buffer);
        }
    } else {
        MPI_Send(recv_msg, MSG_SIZE, MPI_CHAR, 0, 1,
                 MPI_COMM_WORLD);
    }

    MPI_Finalize();
    return 0;
}