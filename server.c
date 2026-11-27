#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#define PORT 23
#define BUF_SIZE 256

int main(void) {
	int server = socket(AF_INET, SOCK_STREAM, 0);
	if (server < 0) {
		perror("socket");
		return 1;
	}

	int opt = 1;
	setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

	struct sockaddr_in addr = {0};
	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(INADDR_ANY);
	addr.sin_port = htons(PORT);


	if (bind(server, (struct sockaddr *)&addr, sizeof(addr)) < 0) {
		perror("bind (use sudo for port 23)");
		close(server);
		return 1;
	}

	if (listen(server, 1) < 0) {
		perror("Listen");
		close(server);
		return 1;
	}

	printf("Server listening on port %d...\n", PORT);

	for (;;) {
		int client = accept(server, NULL, NULL);
		if (client < 0) {
			perror("accept");
			continue;
		}

		char buf[BUF_SIZE];
		ssize_t n = recv(client, buf, sizeof(buf) - 1, 0);
		if (n > 0) {
			buf[n] = '\0';
			buf[strcspn(buf, "\r\n")] = '\0';

			printf("Client sent: %s\n", buf);

			if (strcmp(buf, "ping") == 0) {
				const char *reply = "Hello\n";
				send(client, reply, strlen(reply), 0);
			} else {
				const char *reply = "Unknown\n";
				send(client, reply, strlen(reply), 0);
			}
		}

		close(client);
	}

	close(server);
	return 0;

}

