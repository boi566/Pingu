#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
int main(int argc, char **argv) {
if(argc == 2) {
struct sockaddr_in socking_off;
memset(&socking_off , 0 , sizeof(socking_off));
socking_off.sin_family = AF_INET;
if(inet_pton(AF_INET , argv[1] , &socking_off.sin_addr) == 1) {
printf("address went through clean like butter.\n");
return 0;
}
else {
printf("oops! tough break, man.\n");
return 3;
}
}
else {
printf("error.\n");
return 4;
}
}