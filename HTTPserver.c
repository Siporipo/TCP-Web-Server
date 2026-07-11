#include <stdio.h>
#include <stdlib.h>
#include <stddef.h>
#include <errno.h>
#include <string.h>

#include <sys/socket.h>
#include <sys/types.h>
#include <netdb.h>
#include <unistd.h>

int main() {
	int mySocket = socket(AF_INET, SOCK_STREAM, 0);
	if (mySocket < 0) {
		perror("Unable to open socket");
		return (EXIT_FAILURE);
	}	
	printf("Socket %d successfully opened!/n", mySocket);

	struct addrinfo hints;
	struct addrinfo *result;
	memset(&hints, 0, sizeof(hints));

	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_STREAM;
	hints.ai_flags = AI_PASSIVE;

	int status = getaddrinfo(NULL, "8008", &hints, &result);
	if (status != 0) {
		fprintf(stderr, "getaddrinfo error: %s\n", gai_strerror(status));
		return (EXIT_FAILURE);
	}

	status = bind(mySocket, result->ai_addr, result->ai_addrlen);
	if (status == -1) {
		perror("Failed to bind socket!");
	}
	printf("Socket binded successfully!");


	close(mySocket);
       	return 0;
}
