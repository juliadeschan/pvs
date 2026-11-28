#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

const int TOTAL = 10000000;

int main(int argc, char **args) {
	int rank, size, sendcount, C, sendC, *A, *B, *recvbufA, *recvbufB;

    MPI_Init(&argc, &args);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);

	// Declare the Matrices
	if (rank == 0) {
		A = malloc(sizeof(int) * TOTAL);
		B = malloc(sizeof(int) * TOTAL);
		C = 0;

		for (int i = 0; i < TOTAL; i++) {
			A[i] = 1;
			B[i] = 5;
		}
	}

	sendcount = TOTAL / size;
	if (rank < TOTAL % size)
		sendcount++;

	recvbufA = malloc(sizeof(int) * sendcount);
	recvbufB = malloc(sizeof(int) * sendcount);
	sendC = 0;

	// Send the Arrays
	MPI_Scatter(A, sendcount, MPI_INT, recvbufA, sendcount, MPI_INT, 0,
				MPI_COMM_WORLD);

	MPI_Scatter(B, sendcount, MPI_INT, recvbufB, sendcount, MPI_INT, 0,
				MPI_COMM_WORLD);

	// Calculate the Dotproduct
	for (int i = 0; i < sendcount; i++)
		sendC += recvbufA[i] * recvbufB[i];

	// Calculate the Sum of the Data provided by the processes
	MPI_Reduce(&sendC, &C, 1, MPI_INT, MPI_SUM, 0, MPI_COMM_WORLD);

	free(recvbufA);
	free(recvbufB);

	if (rank == 0) {
		// Print out the Data to check
		printf("The Result is %d! \n", C);

		free(A);
		free(B);
	}

	// Close application
	MPI_Finalize();
	return 0;
}