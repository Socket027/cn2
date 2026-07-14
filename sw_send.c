#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <netinet/in.h>
#include <sys/time.h>
#include <signal.h>
#include <fcntl.h>
#include <time.h>

#define MAXBUF 1024
#define PORT 50000
#define STR "This is Stop and Wait ARQ"
#define TIMEOUT 5
char mystr[MAXBUF];
struct itimerval value;
struct frame fr;
int sock,fcount=0;

struct head {
   int seqno,ackno,frmno;
   };

struct frame {
  struct head header;
  char data [MAXBUF];
  };


void timestamp(){
    time_t rawtime;
    struct tm *info;
    char buffer[10];

    time(&rawtime);
    info = localtime(&rawtime);
    strftime(buffer, sizeof(buffer), "%H:%M:%S", info);
    printf("%s: ", buffer);
    }

void handler(int sig){
   int n,ack,fno;//n, seq;
   struct frame f;
   switch(sig){
    	case SIGIO :
		//printf("SIGIO................\n");
		n = recv(sock, &f, sizeof(f), 0);
		ack = f.header.ackno;
		fno = f.header.frmno;
		timestamp();
		printf("SUCCESS: Ack[%d] %d received (%d bytes.) \n",fno,ack,n);
		fr.header.seqno = ack;
  		fr.header.ackno = -1;
		sprintf(mystr, "%d ", fcount);
		strcat(mystr,STR);
		fr.header.frmno = fcount++;
  		strcpy(fr.data, mystr);
  		//send(sock, &fr, sizeof(fr), 0);
		timestamp();
		printf("TRANSIT: Sending new frame[%d] %d\n",fr.header.frmno,ack);
		//sleep(2);
		send(sock, &fr, sizeof(fr), 0);
		value.it_value.tv_sec = TIMEOUT;
  		setitimer(ITIMER_REAL, &value, 0);
		sleep(2);
		break;

	case SIGALRM :
		timestamp();
		printf("TIMEOUT: Frame[%d] %d retransmitted.....\n",fr.header.frmno,fr.header.seqno);
		printf("===============================================\n");
		send(sock, &fr, sizeof(fr), 0);
		value.it_value.tv_sec = TIMEOUT;
  		setitimer(ITIMER_REAL, &value, 0);
		break;
	}
   }


int main(int argc, char *argv[]) {
   struct sockaddr_in recvr;
   struct sigaction ioact,alrmact;
   timestamp();

   if(argc!=2) {
      printf("\tUsage: %s <IP address of the Receiver Machine!>\n\n",argv[0]);
      exit(-1);
      }
   memset(&recvr,0,sizeof(recvr));
   recvr.sin_family = AF_INET;
   recvr.sin_port = htons(PORT);
   if(inet_aton(argv[1],&recvr.sin_addr)==0) {
      perror("Address conversion error!");
      exit(-2);
      }

   if((sock = socket(AF_INET,SOCK_STREAM,0)) < 0) {
      perror ("Socket error!: ");
      exit(-2);
      }

   if(connect(sock,(struct sockaddr *)&recvr,sizeof(recvr)) < 0) {
      perror ("No channel could be established!: ");
      exit(-3);
      }

   printf("Channel established.\n");

   ioact.sa_handler = handler;
   sigemptyset(&ioact.sa_mask);
   sigaddset(&ioact.sa_mask, SIGALRM);
   sigaction(SIGIO, &ioact, NULL);

   alrmact.sa_handler = handler;
   sigemptyset(&alrmact.sa_mask);
   sigaddset(&alrmact.sa_mask, SIGIO);
   sigaction(SIGALRM, &alrmact, NULL);

   fcntl(sock, F_SETOWN, getpid());
   fcntl(sock, F_SETFL, O_ASYNC);

   fr.header.seqno = 0;
   fr.header.ackno = -1;
   fr.header.frmno = fcount++;
   strcpy(fr.data, STR);
   timestamp();
   printf("TRANSIT: Sending first frame[%d] 0\n",fr.header.frmno);
   send(sock, &fr, sizeof(fr), 0);
   value.it_value.tv_sec = TIMEOUT;
   setitimer(ITIMER_REAL, &value, 0);

   for(;;) {
      sleep(10);
      }

   close(sock);
   return 0;
   }
