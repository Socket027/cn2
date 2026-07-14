// sr_receiver.c
#include <stdio.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 50000
#define MAXBUF 1024
#define WINDOW_SIZE 4

struct frame {
    int seqno;
    char data[MAXBUF];
};

int received[100] = {0};

int main() {
    int sock, comm, base = 0;
    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);
    struct frame fr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr*)&server, sizeof(server));
    listen(sock, 5);

    comm = accept(sock, (struct sockaddr*)&client, &len);
    printf("SR Receiver Ready\n");

    while(1) {
        recv(comm, &fr, sizeof(fr), 0);

        if(fr.seqno >= base && fr.seqno < base + WINDOW_SIZE) {
            printf("Received Frame %d\n", fr.seqno);
            received[fr.seqno] = 1;
            send(comm, &fr.seqno, sizeof(fr.seqno), 0);

            while(received[base]) base++;
        } else {
            printf("Out of window frame %d discarded\n", fr.seqno);
        }
    }

    close(sock);
    return 0;
}