#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SERVER_PATH "unix_udp_server"
#define CLIENT_PATH "unix_udp_client"

int main()
{
    int sockfd;
    struct sockaddr_un server_addr, client_addr;
    socklen_t len;
    char buffer[100];

    unlink(CLIENT_PATH);

    sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);

    client_addr.sun_family = AF_UNIX;
    strcpy(client_addr.sun_path, CLIENT_PATH);

    bind(sockfd, (struct sockaddr *)&client_addr, sizeof(client_addr));

    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SERVER_PATH);

    while (1)
    {
        printf("Enter message: ");
        fgets(buffer, sizeof(buffer), stdin);

        sendto(sockfd, buffer, strlen(buffer), 0,
               (struct sockaddr *)&server_addr, sizeof(server_addr));

        len = sizeof(server_addr);

        memset(buffer, 0, sizeof(buffer));

        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&server_addr, &len);

        printf("Server: %s\n", buffer);
    }

    close(sockfd);
    unlink(CLIENT_PATH);

    return 0;
}