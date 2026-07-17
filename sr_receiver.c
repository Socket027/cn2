// sr_receiver.c




#include <stdio.h>
#include <stdlib.h>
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

int received[TOTAL_FRAMES] = {0};

int main() {

    int sock;
    int comm;
    int base = 0;

    struct sockaddr_in server, client;
    socklen_t len = sizeof(client);

    struct frame fr;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (struct sockaddr *)&server, sizeof(server));

    listen(sock, 5);

    printf("SR Receiver Ready...\n");

    comm = accept(sock, (struct sockaddr *)&client, &len);

    while(1) {

        int n = recv(comm, &fr, sizeof(fr), 0);

        if(n <= 0) {
            printf("Sender disconnected\n");
            break;
        }

        if(fr.seqno >= base &&
           fr.seqno < base + WINDOW_SIZE) {

            if(!received[fr.seqno]) {

                printf("Received Frame %d\n", fr.seqno);

                received[fr.seqno] = 1;
            }

            send(comm, &fr.seqno, sizeof(fr.seqno), 0);

            while(base < TOTAL_FRAMES &&
                  received[base]) {

                base++;
            }

            if(base == TOTAL_FRAMES) {

                printf("All frames received.\n");

                break;
            }

        } else {

            printf("Out of window frame %d discarded\n",
                   fr.seqno);
        }
    }

    close(comm);
    close(sock);

    return 0;
}





