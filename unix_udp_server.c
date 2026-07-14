#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SERVER_PATH "unix_udp_server"

int main()
{
    int sockfd;
    struct sockaddr_un server_addr, client_addr;
    socklen_t len;
    char buffer[100];

    unlink(SERVER_PATH);

    sockfd = socket(AF_UNIX, SOCK_DGRAM, 0);

    server_addr.sun_family = AF_UNIX;
    strcpy(server_addr.sun_path, SERVER_PATH);

    bind(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr));

    printf("UDP Server Waiting...\n");

    while (1)
    {
        len = sizeof(client_addr);
        memset(buffer, 0, sizeof(buffer));

        recvfrom(sockfd, buffer, sizeof(buffer), 0,
                 (struct sockaddr *)&client_addr, &len);

        printf("Client: %s\n", buffer);

        sendto(sockfd, "Hello Client", 12, 0,
               (struct sockaddr *)&client_addr, len);
    }

    close(sockfd);
    unlink(SERVER_PATH);

    return 0;
}