#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 23
#define BUF_SIZE 256

int main(void) {
	int client = socket(AF_INET, SOCK_STREAM, 0);
	if (client < 0) {
		perror("socket");
		return 1;

	}

	struct sockaddr_in serv_addr = {0};
	serv_addr.sin_family = AF_INET;
	serv_addr.sin_port = htons(PORT);
	inet_pton(AF_INET, "172.25.140.150", &serv_addr.sin_addr);

	if (connect(client, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
		perror("connect");
		close(client);
		return 1;
	}

	const char *msg = "ping\n";
	send(client, msg, strlen(msg), 0);

	char reply[BUF_SIZE];
	ssize_t n = recv(client, reply, sizeof(reply) - 1, 0);
	if (n > 0) {
		reply[n] = '\0';
		printf("Server replies: %s", reply);

	}

	close(client);

	return 0;
}

