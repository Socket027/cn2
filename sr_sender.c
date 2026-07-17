// sr_sender.c


/////////////////////////////////////sender



#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <arpa/inet.h>
#include <unistd.h>

#define PORT 50000
#define MAXBUF 1024
#define WINDOW_SIZE 4
#define TOTAL_FRAMES 10

struct frame {
    int seqno;
    char data[MAXBUF];
};

int acked[TOTAL_FRAMES] = {0};
int sent[TOTAL_FRAMES] = {0};

int main(int argc, char *argv[]) {

    if(argc != 2) {
        printf("Usage: %s <Receiver IP>\n", argv[0]);
        return 1;
    }

    int sock;
    int base = 0;

    struct sockaddr_in server;
    struct frame fr[TOTAL_FRAMES];

    for(int i = 0; i < TOTAL_FRAMES; i++) {
        fr[i].seqno = i;
        sprintf(fr[i].data, "Frame %d", i);
    }

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    inet_pton(AF_INET, argv[1], &server.sin_addr);

    connect(sock, (struct sockaddr *)&server, sizeof(server));

    while(base < TOTAL_FRAMES) {

        /* Send only NEW frames */
        for(int i = base;
            i < base + WINDOW_SIZE && i < TOTAL_FRAMES;
            i++) {

            if(!sent[i]) {

                send(sock, &fr[i], sizeof(fr[i]), 0);

                printf("Sent Frame %d\n", i);

                sent[i] = 1;
            }
        }

        int ack;

        int n = recv(sock, &ack, sizeof(ack), 0);

        if(n <= 0) {
            printf("Receiver disconnected.\n");
            break;
        }

        printf("ACK received: %d\n", ack);

        acked[ack] = 1;

        while(base < TOTAL_FRAMES && acked[base])
            base++;
    }

    close(sock);

    return 0;
}