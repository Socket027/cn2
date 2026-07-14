#include <stdio.h>
#include <string.h>
int main() {
char received[100], divisor[20];
char temp[100];
int receivedLen, divisorLen;
int error = 0;
printf("Enter Received Codeword: ");
scanf("%s", received);
printf("Enter Generator (Divisor): ");
scanf("%s", divisor);
receivedLen = strlen(received);
divisorLen = strlen(divisor);
strcpy(temp, received);
for(int i = 0; i <= receivedLen - divisorLen; i++) {
if(temp[i] == '1') {
for(int j = 0; j < divisorLen; j++) {
temp[i + j] =
(temp[i + j] == divisor[j]) ? '0' : '1';
}
}
}
printf("\nRemainder: ");
for(int i = receivedLen - divisorLen + 1; i < receivedLen; i++) {
printf("%c", temp[i]);
if(temp[i] != '0')
error = 1;
}
if(error) printf("\n\nError Detected in Received Data.\n");
else printf("\n\nNo Error Detected. Data Accepted.\n");
return 0;
}