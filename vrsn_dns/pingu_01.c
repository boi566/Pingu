#include <sys/time.h>
#include <stdint.h>
#include <stdio.h>
#include <netdb.h>
#include <stdlib.h>
#include <signal.h>
#include <string.h>
#include <errno.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <netinet/ip.h>
#include <netinet/ip_icmp.h>
volatile sig_atomic_t nuke;
void panhandler(int sigma) {
	nuke = 1;
}
int main(int argc, char **argv)
{
	if (argc == 2 || argc == 3 || argc == 4) {
		int son = 0;
		int daughter = 0;
		int cont = 4;
		int tmot = 1;
		struct sockaddr_in socking_off;
		memset(&socking_off, 0, sizeof(socking_off));
		socking_off.sin_family = AF_INET;
		if (inet_pton(AF_INET, argv[1], &socking_off.sin_addr) == 1) {
			printf("address is valid.\n");
			}
		else {
			struct addrinfo hitz;
			memset(&hitz , 0 , sizeof(hitz));
			hitz.ai_family = AF_INET;
			hitz.ai_socktype = SOCK_RAW;
			struct addrinfo *snl = NULL;
			int stat = getaddrinfo(argv[1] , NULL , &hitz , &snl);
			if(stat != 0) {
				printf("%s\n" , gai_strerror(stat));
				return 1;
			}
			struct sockaddr_in *pk = ((struct sockaddr_in *)snl->ai_addr);
			socking_off.sin_addr = pk->sin_addr;
			freeaddrinfo(snl);
		}
			int socked_off = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
			if (socked_off < 0) {
				printf("yo homie use this as root.\n");
				return 1;
			}
			if(argc == 4) {
				long tpot = atoi(argv[3]);
				if(tpot > 0) {
					tmot = tpot;
				}
				else {
					printf("enter a valid timeout.\n");
					close(socked_off);
					return 1;
				}
				}
			struct timeval timmeh = {1, 0};
			timmeh.tv_sec = tmot;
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
			errno = 0;
			if(argc >= 3) {
			long erty = atoi(argv[2]);
			if(erty > 0) {
				cont = erty;
			}
			else {
				printf("enter a valid positive integer.\n");
				close(socked_off);
				return 1;
			}
			}
			double rtmn = 0.0;
			double rtmax = 0.0;
			double sm = 0.0;
			printf("pinging %s %d time(s)\n" , argv[1] , cont);
			struct sigaction opi;
			memset(&opi , 0 , sizeof(opi));
			opi.sa_handler = panhandler;
			sigemptyset(&opi.sa_mask);
			if(sigaction(SIGINT , &opi , NULL) < 0) {
				printf("sigaction failed.\n");
				close(socked_off);
				return 1;
			}
			for(int poop = 1; poop <= cont && !nuke; poop++) {
			sleep(1);
			if(nuke) {
				break;
			}
			socking_in.icmp_seq = htons(poop);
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
			son++;
			char buffalo[1024];
			struct sockaddr_in funk;
			socklen_t funk_tuff = sizeof(funk);
			ssize_t pb = recvfrom(socked_off, buffalo, sizeof(buffalo), 0, (struct sockaddr *) & funk, &funk_tuff);
			if (pb < 0) {
				if (errno == EAGAIN || errno == EWOULDBLOCK) {
					printf("timed out on sequence %d.\n" , poop);
					continue;
				} 
				else if(errno == EINTR && nuke == 1) {
					break;
				}
				else {
					printf("no recieveo.\n");
					continue;
				}
			}
			//lotta lil money
			struct ip *llm = (struct ip *) buffalo;
			if (pb < (ssize_t) sizeof(struct ip)) {
				printf("packet too short cuz ykwims.\n");
				continue;
			}
			if(llm->ip_hl < 5) {
				printf("abnormal packet.\n");
				continue;
			}
			size_t bite = (size_t) llm->ip_hl * 4;
			if ((size_t) pb < bite + sizeof(struct icmp)) {
				printf("packet cut b4 icmp headr.\n");
				continue;
			}
			struct icmp *aura = (struct icmp *) (buffalo + bite);
			if (aura->icmp_type != ICMP_ECHOREPLY || aura->icmp_id != u || aura->icmp_seq != socking_in.icmp_seq) {
				if(aura->icmp_type == ICMP_TIMXCEED) {
					printf("time exceeded.\n");
					continue;
				}
				else if(aura->icmp_type == ICMP_UNREACH) {
					printf("dest unreachable.\n");
					continue;
				}
				else {
					printf("packet recieved but it aint match with your echo.\n");
					continue;
				}
			}
			struct timeval 	enidg;
			int israel = gettimeofday(&enidg, NULL);
			if (israel < 0) {
				printf("yo clock broken.\n");
				close(socked_off);
				return 1;
			}
			double tootsie = ((enidg.tv_sec - begingig.tv_sec) * 1000.0) + ((enidg.tv_usec - begingig.tv_usec) / 1000.0);
			sm += tootsie;
			if(daughter == 0) {
				rtmn = tootsie;
				rtmax = tootsie;
			}
			else {
				if(tootsie < rtmn) {
					rtmn = tootsie;
				}
				if(tootsie > rtmax) {
					rtmax = tootsie;
				}
			}
			char jerusalem[INET_ADDRSTRLEN];
			const char *nairobi = inet_ntop(AF_INET , &funk.sin_addr , jerusalem , sizeof(jerusalem));
			if(nairobi == NULL) {
				printf("unable to write ip addy.\n");
				close(socked_off);
				return 1;
			}
			daughter++;
			printf("response recieved.\n");
			printf("time taken: %.5f milliseconds\n", tootsie);
			printf("seq no.: %u\n" , ntohs(aura->icmp_seq));
			printf("response ip: %s\n" , jerusalem); 
			printf("TTL: %u\n\n" , llm->ip_ttl);
			}
			if(son == 0) {
			printf("unable to calculate percentage.\n");
			close(socked_off);
			return 1;
			}
			double hornbill = ((double)(son - daughter) / son) * 100;
			printf("total packets sent: %d\n" , son);
			printf("total packets recieved: %d\n" , daughter);
			printf("packet loss: %.1f%%\n" , hornbill);
			if(daughter == 0) {
				printf("error computing rtt as no packets recieved.\n");
				close(socked_off);
				return 1;
			}
			double deejay = sm / daughter;
			printf("RTT max: %.5f\n" , rtmax);
			printf("RTT min: %.5f\n" , rtmn);
			printf("RTT avg: %.5f\n" , deejay);
			close(socked_off);
			return 0;
		} else {
		printf("usage: %s <ipv4-address/dns-hostname> <optional-packet-send-count (default is 4.)> <optional-timeout (default is 1.)>\n" , argv[0]);
		return 1;
	}
}
