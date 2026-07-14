#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Usage: %s <Server_IP> <Port>\n", argv[0]);
        return 1;
    }

    int sockfd, port = atoi(argv[2]);
    struct sockaddr_in server;
    char buffer[1024];

    sockfd = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(port);

    inet_pton(AF_INET, argv[1], &server.sin_addr);

    connect(sockfd, (struct sockaddr *)&server, sizeof(server));

    printf("Enter Message: ");
    fgets(buffer, sizeof(buffer), stdin);

    send(sockfd, buffer, strlen(buffer), 0);

    memset(buffer, 0, sizeof(buffer));

    recv(sockfd, buffer, sizeof(buffer), 0);

    printf("Echo from Server: %s", buffer);

    close(sockfd);

    return 0;
}