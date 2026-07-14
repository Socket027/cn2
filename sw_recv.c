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

void sendAck(int com, int ackw, int fno, int th) {
struct frame f;
f.header.seqno = -1;
f.header.ackno = ackw;
f.header.frmno = fno;
timestamp();
printf("Sending Ack[%d] %d (Reply) .... ...... \n",fno,ackw);
send(com,&f,sizeof(f),0);
}


int main(int argc, char *argv[]) {
struct sockaddr_in this, sendr;
int sock, comm, count,n,sno;
socklen_t len;
int seq,ack=0,flag=1,noise;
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
count = 0;
noise=0;
/* Stop & Wait ARQ: */
for(;;) {
/*   if(count>=5) {
      noise = rand() % 5;
      count = 0;
      }*/

   n = recv(comm,&frm,sizeof(frm),0);
   seq = frm.header.seqno;
   sno = frm.header.frmno;
   flag=1;
   if(count==0) {
      timestamp();
      switch(noise) {
   	case 0: printf("Normal Operation: ...... ......\n");
        	printf("=========================================\n");
        	break;
   	case 1: printf("Frame Lost:...... ......\n");
        	printf("==================================\n");
		flag=0;
		break;
   	case 2: printf("Damaged Frame: ...... ......\n");
        	printf("======================================\n");
		flag=0;
        	break;
	case 3: printf("Ack Lost: ...... ......\n");
        	printf("=================================\n");
		flag=0;
        	break;
	case 4: printf("Delayed Ack: ...... ......\n");
        	printf("====================================\n");
		break;
	}
     if(noise!=0) sleep(TIMEOUT+1);
     }

   if(flag) {
      timestamp();
      if(seq!=ack) {
	 printf("Duplicate: Received Old frame[%d] %d, Discarding frame!\n",ack,sno);
	 }
      else {
         printf ("Received frame[%d] %d, from sender(%d bytes).\n",sno,seq,n);
         ack = seq ^ 1; //ack is alternate of seq
         sendAck(comm,ack,sno,atoi(argv[1]));
         //frno=sno;
         }
      }
   count++;
   if (count>=5) {
      noise=(noise+1)%5;
      count=0;
      }
   }
close(comm);
close(sock);
return 0;
}






