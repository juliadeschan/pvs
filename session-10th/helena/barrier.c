#include <stdlib.h>
#include <mpi.h>
#include <stdio.h>
#include <string.h>

//Aufgabe 3 a: Synchronisation von zwei Prozessen mit synchronen Einzeltransferoperationen im Ring
//b: möglich mit asynchronen blockierenden Einzeltransferoperationen oder asynchrone, nicht-blockierende Einzeltransferoperationen
int main(int argv, char** args){

    int rank, size, sync; 
    int tag = 0; 
    MPI_Status stat;

    char* msg = malloc(sizeof(char)*30);


    MPI_Init(&argv, &args);
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    if(rank == 0){

        fprintf(stdout, "Enter the rank of the Process to synchronize with its next neighbour: \n");
        scanf("%d", &sync); 
    }

    MPI_Bcast(&sync, 1, MPI_INT, 0, MPI_COMM_WORLD);


    if(rank == sync){
        strcpy(msg, "synchronization");
        MPI_Send(msg, 30, MPI_CHAR, (sync + 1)%size, 0, MPI_COMM_WORLD);
        MPI_Recv(msg, 30, MPI_CHAR, (sync+1)%size, 0, MPI_COMM_WORLD, &stat);
        printf("%s\n", msg);
    }

    if(rank == (sync + 1)%size){
        MPI_Recv(msg, 30, MPI_CHAR, sync, 0, MPI_COMM_WORLD, &stat);
        printf("%s\n", msg);
        strcpy(msg, "syncin");
        MPI_Send(msg, 30, MPI_CHAR, sync, 0, MPI_COMM_WORLD);
    }

MPI_Finalize(); 
return 0; 

    
    



}
