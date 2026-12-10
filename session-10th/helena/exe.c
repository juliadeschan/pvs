#include <stdlib.h>
#include <mpi.h>
#include <stdio.h>
#include <string.h>


int main(int argv, char** args){
    int rank, size, num;
    int tag = 0;
    MPI_Status stat;
    char* msg = malloc(sizeof(char)* 64);

    MPI_Init(&argv, &args);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank == 0){
        printf("Enter a number: \n");
        scanf("%d", &num);

        MPI_Send(&num, 1, MPI_INT, 1, 0, MPI_COMM_WORLD);

        MPI_Recv(msg, 64, MPI_CHAR, 1, 0, MPI_COMM_WORLD, &stat);
        printf("%s\n", msg);
    }

    if(rank == 1){
        MPI_Recv(&num, 1, MPI_INT, 0, 0, MPI_COMM_WORLD, &stat);

        int r = rand(); 
        if(r == num){
            strcpy(msg, "The numbers ARE Equal!");
        }else{
            strcpy(msg, "The numbers ARE NOT Equal!");
        }

        MPI_Send(msg, 64, MPI_CHAR, 0, 0, MPI_COMM_WORLD);
    }

free(msg);
MPI_Finalize();
return 0;
}