#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include "mpi.h" // steuerung + shift + p → Edit Configuration (UI) → /usr/bin/mpicc

// task: implement a global broadcast across N MPI ranks arranged in a static ring (not using MPI_Bcast or MPI_Reduce
// I was implementing it in such a way that we can send one integer around

int main(int argc, char** argv) {
    int rank, size, root = 0;
    MPI_Init(&argc, &argv);
    MPI_Comm_size(MPI_COMM_WORLD, &size);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);

    int middle = size/2; 
    int neighbor_1 = (rank + 1) % size;
    int neighbor_2 = (rank + (size-1)) % size;
    int *message_buf = malloc(sizeof(int));

    if (rank == root)
    {
        *message_buf = 111;
        MPI_Send(message_buf, 1, MPI_INT, neighbor_1, 0, MPI_COMM_WORLD);
        MPI_Send(message_buf, 1, MPI_INT, neighbor_2, 0, MPI_COMM_WORLD);
    }
    
    if(rank != root) {
        MPI_Recv(message_buf, 1, MPI_INT, rank > middle ? neighbor_1 : neighbor_2, 0, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
    }

    if(rank != middle) {
        MPI_Send(message_buf, 1, MPI_INT, rank > middle ? neighbor_2 : neighbor_1, 0, MPI_COMM_WORLD);
    }
    
    printf("my rank: %d and my message buffer contains: %d\n", rank, *message_buf);

    free(message_buf);
    MPI_Finalize();
    return 0;
}