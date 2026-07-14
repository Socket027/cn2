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
    char buffer[1024];
    struct sockaddr_in server;
    socklen_t len;

    sockfd = socket(AF_INET, SOCK_DGRAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    inet_pton(AF_INET, argv[1], &server.sin_addr);

    while (1)
    {
        printf("Enter Message: ");
        fgets(buffer, sizeof(buffer), stdin);

        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&server, sizeof(server));

        memset(buffer, 0, sizeof(buffer));

        len = sizeof(server);

        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&server, &len);

        printf("Echo from Server: %s", buffer);
    }

    close(sockfd);

    return 0;
}