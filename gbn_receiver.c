#include <stdio.h>
#include <strings.h>
#include <stdlib.h>
#include <arpa/inet.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <unistd.h>
#include <time.h>

#define MAXBUF 1024
#define PORT 50000
#define TIMEOUT 5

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

void sendAck(int com, int ackw, int th) {
struct frame f;
int noise;//,len;
noise=rand()%10;
if(noise < th) {
  f.header.seqno = -1;
  f.header.ackno = ackw;
  f.header.nakno = -1;
  send(com,&f,sizeof(f),0);
  //print sending...
  }
  else printf("Channel is too noisy!!!\n"); 
//timestamp();
}

void sendNak(int com, int nak, int th) {
struct frame f;
int noise;//,len;
noise=rand()%10;
if(noise < th) {
  f.header.seqno = -1;
  f.header.ackno = -1;
  f.header.nakno = nak;
  send(com,&f,sizeof(f),0);
  //print sending...
  }
  else printf("Channel is too noisy!!!\n"); 
//timestamp();
}


int main(int argc, char *argv[]) {
struct sockaddr_in this, sendr;
int sock, comm,n;// count,n,sno;
socklen_t len;
int seq,ack=0;//,noise;//flag, expected ack=0
struct frame frm;

if(argc!=2) {
   printf("\tUsage: %s <noise threshold level>\n\n",argv[0]);
   exit(-1);
   }


bzero(&this,sizeof(this));
this.sin_family = AF_INET;
this.sin_port = htons(PORT);
this.sin_addr.s_addr = INADDR_ANY;

//printf("Enter mode (0 - 4): ");
//scanf("%d",&noise);

if((sock = socket(AF_INET,SOCK_STREAM,0)) < 0) {
   perror ("Socket error!: ");
   exit(-2);
   }

if(bind(sock,(struct sockaddr *)&this,sizeof(this)) < 0) {
   perror ("Bind error!: ");
   exit(-3);
   }

listen(sock,10);
len = sizeof(sendr);
bzero(&sendr,len);

if((comm = accept(sock,(struct sockaddr *)&sendr,&len)) < 0) {
   perror ("Channel error!: ");
   exit(-4);
   }
timestamp();
printf("Channel established with %s at port %d \n",inet_ntoa(sendr.sin_addr),ntohs(sendr.sin_port));
//count = 0;
//noise=0;
/* Stop & Wait ARQ: */
for(;;) {
   n = recv(comm,&frm,sizeof(frm),0);
   seq = frm.header.seqno;
   if(seq==ack) {//received new frame
      ack++;
      printf("new frame %d received \t ",seq);
      printf("sending Ack %d\n",ack);
      sendAck(comm,ack,atoi(argv[1]));
      }
   else if(seq<ack){//old frame received
      printf("duplicate frame %d received \t ",seq);
      printf("...sending Ack %d\n",ack);
      sendAck(comm,ack,atoi(argv[1]));
      }
   else {//out of order frame
      printf("out of order frame %d received \t ",seq);
      printf("... sending Noack %d\n",ack);
      sendNak(comm,ack,atoi(argv[1]));
      }
 //  }
   if(n==0) break;
   }
close(comm);
close(sock);
return 0;
}
