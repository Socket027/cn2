#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>

#define SOCKET_PATH "unix_tcp_socket"

int main() {
    int server_fd, client_fd;
    struct sockaddr_un addr;
    char buffer[100];

    unlink(SOCKET_PATH);

    server_fd = socket(AF_UNIX, SOCK_STREAM, 0);

    addr.sun_family = AF_UNIX;
    strcpy(addr.sun_path, SOCKET_PATH);

    bind(server_fd, (struct sockaddr *)&addr, sizeof(addr));

    listen(server_fd, 5);

    printf("Waiting for client...\n");
while(1){
    client_fd = accept(server_fd, NULL, NULL);

    read(client_fd, buffer, sizeof(buffer));
    printf("Client: %s\n", buffer);

    write(client_fd, "Hello Client", 12);

    close(client_fd);
}
    close(server_fd);

    unlink(SOCKET_PATH);

    return 0;
}