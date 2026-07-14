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
int sock,window,slast,srecent;//fcount=0;

struct head {
   int seqno,ackno,nakno;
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
   int ack,nak,n;//, seq;
   struct frame f;
   switch(sig){
    	case SIGIO :
		//printf("SIGIO................\n");
		n = recv(sock, &f, sizeof(f), 0);
		ack = f.header.ackno;
		nak = f.header.nakno;
		timestamp();
		if((nak > -1) && (ack == -1)){
		  printf("Received Nak %d\t",nak);
		  srecent=nak;
		  }
		else {
		  printf("Ack %d received(%d bytes)\t",ack,n);
		  slast = ack;
		  }
		break;
	case SIGALRM :
		timestamp();
		printf("TIMEOUT: going back to slast = %d\n",slast);
		printf("===============================================\n");
		srecent = slast;
		break;
	case SIGINT:
		close(sock);
		printf("Thanks of using this...Exiting.\n");
		exit(0);
		break;
	}
   }


int main(int argc, char *argv[]) {
   struct sockaddr_in recvr;
   struct sigaction ioact,alrmact,intact;
//   int flags;
   timestamp();

   if(argc!=3) {
      printf("\tUsage: %s <IP address of the Receiver><send window>\n\n",argv[0]);
      exit(-1);
      }
   window=atoi(argv[2]);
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

   intact.sa_handler = handler;
   sigemptyset(&intact.sa_mask);
   //sigaddset(&intact.sa_mask, SIGIO);
   sigaction(SIGINT, &intact, NULL);

   fcntl(sock, F_SETOWN, getpid());
   fcntl(sock, F_SETFL, O_ASYNC);

   slast = srecent = 0;
   for(;;) {
	if(srecent > (slast+window-1)){
	   printf("Window is exhusted, waiting for timer to timeout.\n");
	   sleep(3);
	   }
	else {
	   fr.header.seqno = srecent;
	   fr.header.ackno = -1;
	   fr.header.nakno = -1;
	   strcpy(fr.data, STR);
	   timestamp();
	   printf("TRANSIT: Sending frame[%d]",fr.header.seqno);
	   send(sock, &fr, sizeof(fr), 0);
	   value.it_value.tv_sec = TIMEOUT;
	   setitimer(ITIMER_REAL, &value, 0);
	   srecent++;
	   sleep(1);
	   }
      }

   close(sock);
   return 0;
   }
