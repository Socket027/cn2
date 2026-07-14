#include <stdio.h>
#include <string.h>
void xorOperation(char *temp, char *divsr, int divLen) {
for(int i = 1; i < divLen; i++) {
temp[i] = (temp[i] == divsr[i]) ? '0' : '1';
}
}
int main() {
char data[100], divisor[20];
char temp[100], transmitted[100];
int dataLen, divisorLen;
printf("Enter Data Bits: ");
scanf("%s", data);
printf("Enter Generator (Divisor): ");
scanf("%s", divisor);
dataLen = strlen(data);
divisorLen = strlen(divisor);
strcpy(temp, data);
// Append zeros
for(int i = 0; i < divisorLen - 1; i++)
temp[dataLen + i] = '0';
temp[dataLen + divisorLen - 1] = '\0';
char remainder[100];
strcpy(remainder, temp);
for(int i = 0; i <= dataLen - 1; i++) {
if(remainder[i] == '1') {
for(int j = 0; j < divisorLen; j++) {
remainder[i + j] =
(remainder[i + j] == divisor[j]) ? '0' : '1';
}
}
}
strcpy(transmitted, data);
// Append CRC bits
for(int i = 0; i < divisorLen - 1; i++)
transmitted[dataLen + i] = remainder[dataLen + i];
transmitted[dataLen + divisorLen - 1] = '\0';
printf("\nCRC Remainder : ");
for(int i = dataLen; i < dataLen + divisorLen - 1; i++)
printf("%c", remainder[i]);
printf("\nTransmitted Codeword : %s\n", transmitted);
return 0;
}