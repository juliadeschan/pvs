#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char **argv) {
	printf("Row 7.\n");
	int size, rank;
	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);

	char *msg_buf = malloc(sizeof(char) * 30);

	printf("Row 15.\n");

	if (rank == 0) {
		strcpy(msg_buf, "Hello World.");
		MPI_Send(msg_buf, sizeof(msg_buf), MPI_CHAR, 1, 0, MPI_COMM_WORLD);
	}

	int send_to = rank + 1;
	if (send_to >= size)
		send_to = 0;

	printf("Row 26.\n");

	if (rank == 0) {
		MPI_Recv(msg_buf, sizeof(msg_buf), MPI_CHAR, size - 1, 0, MPI_COMM_WORLD,
				 MPI_STATUS_IGNORE);
	} else {
		MPI_Recv(msg_buf, sizeof(msg_buf), MPI_CHAR, rank - 1, 0, MPI_COMM_WORLD,
				 MPI_STATUS_IGNORE);
	}

	printf("%s from %i\n", msg_buf, rank);

	if (rank > 0) {
		MPI_Send(msg_buf, sizeof(msg_buf), MPI_CHAR, send_to, 0, MPI_COMM_WORLD);
	}

	free(msg_buf);
	MPI_Finalize();
	return 0;
}