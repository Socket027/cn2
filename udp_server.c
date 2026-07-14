#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    if (argc != 2)
    {
        printf("Usage: %s <Port>\n", argv[0]);
        return 1;
    }

    int sockfd, port = atoi(argv[1]);
    char buffer[1024];
    struct sockaddr_in server, client;
    socklen_t len;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(port);

    bind(sockfd, (struct sockaddr *)&server, sizeof(server));

    printf("UDP Echo Server Waiting on Port %d...\n", port);

    while (1)
    {
        len = sizeof(client);

        memset(buffer, 0, sizeof(buffer));

        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&client, &len);

        printf("Client: %s", buffer);

        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&client, len);
    }

    close(sockfd);

    return 0;
}