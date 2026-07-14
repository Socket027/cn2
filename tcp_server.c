#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <port>\n", argv[0]);
        return 1;
    }

    int server_fd, client_fd, port = atoi(argv[1]);
    struct sockaddr_in server, client;
    socklen_t len;
    char buffer[1024];

    server_fd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    bind(server_fd, (struct sockaddr *)&server, sizeof(server));
    listen(server_fd, 5);

    printf("Echo Server Waiting on Port %d...\n", port);

    while (1)
    {
        len = sizeof(client);

        client_fd = accept(server_fd,
                           (struct sockaddr *)&client,
                           &len);

        memset(buffer, 0, sizeof(buffer));

        recv(client_fd, buffer, sizeof(buffer), 0);

        printf("Client: %s\n", buffer);

        send(client_fd, buffer, strlen(buffer), 0);

        close(client_fd);
    }
}