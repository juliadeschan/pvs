#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char **argv) {
	int size, rank;
	MPI_Init(&argc, &argv);
	MPI_Comm_size(MPI_COMM_WORLD, &size);
	MPI_Comm_rank(MPI_COMM_WORLD, &rank);

	if (rank == 0) {
		char *message = "Hello World";
		int mes_size = sizeof(message);
		int mes_count = mes_size / sizeof(char);
	}
	int *recv = malloc(mes_size);

	int send_to = rank + 1;
	if (send_to >= size)
		send_to = 0;

	int recv_from = rank - 1;
	if (recv_from <= 0)
		recv_from = size - 1;

	if (rank == 0) {
		MPI_Send(message, mes_count, MPI_CHAR, send_to, 0, MPI_COMM_WORLD);
		MPI_Recv(recv, mes_count, MPI_CHAR, recv_from, 0, MPI_COMM_WORLD);
	} else {
		MPI_Recv(recv, mes_count, MPI_CHAR, recv_from, 0, MPI_COMM_WORLD);
		MPI_Send(message, mes_count, MPI_CHAR, send_to, 0, MPI_COMM_WORLD);
	}

	printf("%s from %i", message, rank);

	free(recv);
	MPI_Finalize();
	return 0;
}