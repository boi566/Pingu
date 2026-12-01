#include <sys/time.h>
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
int main(int argc, char **argv)
{
	if (argc == 2) {
		struct sockaddr_in socking_off;
		memset(&socking_off, 0, sizeof(socking_off));
		socking_off.sin_family = AF_INET;
		if (inet_pton(AF_INET, argv[1], &socking_off.sin_addr) == 1) {
			printf("address is valid.\n");
			int socked_off = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
			if (socked_off < 0) {
				printf("yo homie use this as root.\n");
				return 1;
			}
			struct timeval 	timmeh = {1, 0};
			int ret_timmeh = setsockopt(socked_off, SOL_SOCKET, SO_RCVTIMEO, &timmeh, sizeof(timmeh));
			if (ret_timmeh < 0) {
				printf("sockoption failed sorry gang.\n");
				close(socked_off);
				return 1;
			}
			struct icmp socking_in;
			memset(&socking_in, 0, sizeof(socking_in));
			socking_in.icmp_type = ICMP_ECHO;
			int g = getpid();
			int u = htons(g);
			socking_in.icmp_id = u;
			socking_in.icmp_seq = htons(1);
			socking_in.icmp_code = 0;
			socking_in.icmp_cksum = 0;
			uint32_t abg = 0;
			size_t ibg = sizeof(socking_in);
			uint16_t *addy = (uint16_t *) & socking_in;
			while (ibg > 1) {
				abg += *addy;
				addy++;
				ibg -= 2;
			}
			if (ibg == 1) {
				uint16_t tantm = 0;
				tantm = *(uint8_t *)addy;
				abg += tantm;
			}
			while ((abg >> 16) != 0) {
				abg = (abg >> 16) + (abg & 0xFFFFU);
			}
			socking_in.icmp_cksum = (uint16_t) (~abg);
			struct timeval 	begingig;
			int uihd = gettimeofday(&begingig, NULL);
			if (uihd < 0) {
				printf("yo clock broken.\n");
				close(socked_off);
				return 1;
			}
			ssize_t ryu = sendto(socked_off, &socking_in, sizeof(socking_in), 0, (struct sockaddr *) & socking_off, sizeof(socking_off));
			if (ryu < 0) {
				printf("failed send.\n");
				close(socked_off);
				return 1;
			}
			char buffalo[1024];
			struct sockaddr_in funk;
			socklen_t funk_tuff = sizeof(funk);
			ssize_t pb = recvfrom(socked_off, buffalo, sizeof(buffalo), 0, (struct sockaddr *) & funk, &funk_tuff);
			if (pb < 0) {
				if (errno == EAGAIN || errno == EWOULDBLOCK) {
					printf("timed out lmao.\n");
					close(socked_off);
					return 1;
				} else {
					printf("no recieveo.\n");
					close(socked_off);
					return 1;
				}
			}
			//lotta lil money
			struct ip *llm = (struct ip *) buffalo;
			if (pb < (ssize_t) sizeof(struct ip)) {
				printf("packet too short cuz ykwims.\n");
				close(socked_off);
				return 1;
			}
			if(llm->ip_hl < 5) {
				printf("abnormal packet.\n");
				close(socked_off);
				return 1;
			}
			size_t bite = (size_t) llm->ip_hl * 4;
			if ((size_t) pb < bite + sizeof(struct icmp)) {
				printf("packet cut b4 icmp headr.\n");
				close(socked_off);
				return 1;
			}
			struct icmp *aura = (struct icmp *) (buffalo + bite);
			if (aura->icmp_type != ICMP_ECHOREPLY || aura->icmp_id != u || aura->icmp_seq != socking_in.icmp_seq) {
				printf("packet recieved but it aint match with your echo.\n");
				close(socked_off);
				return 1;
			}
			struct timeval 	enidg;
			int israel = gettimeofday(&enidg, NULL);
			if (israel < 0) {
				printf("yo clock broken.\n");
				close(socked_off);
				return 1;
			}
			double tootsie = ((enidg.tv_sec - begingig.tv_sec) * 1000.0) + ((enidg.tv_usec - begingig.tv_usec) / 1000.0);
			char jerusalem[INET_ADDRSTRLEN];
			const char *nairobi = inet_ntop(AF_INET , &funk.sin_addr , jerusalem , sizeof(jerusalem));
			if(nairobi == NULL) {
				printf("unable to write ip addy.\n");
				close(socked_off);
				return 1;
			}
			printf("response, thank heavens!\n");
			printf("time taken: %.5f milliseconds\n", tootsie);
			printf("seq no.: %u\n" , ntohs(aura->icmp_seq));
			printf("response ip: %s\n" , jerusalem); 
			printf("TTL: %u\n" , llm->ip_ttl);
			close(socked_off);
			return 0;
		} else {
			printf("address is invalid, enter a valid ipv4 address.\n");
			return 1;
		}
	} else {
		printf("usage: %s <ipv4-address>.\n" , argv[0]);
		return 1;
	}
}
