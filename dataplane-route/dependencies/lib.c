#include <sys/ioctl.h>
#include <net/if.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <linux/if_packet.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <net/if.h>
#include <unistd.h>
#include <asm/byteorder.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

#include "lib.h"


int interfaces[ROUTER_NUM_INTERFACES];

int get_sock(const char *if_name)
{
    int res;
    int s = socket(AF_PACKET, SOCK_RAW, 768);
    DIE(s == -1, "socket error!");


    struct ifreq intf;

    strcpy(intf.ifr_name, if_name);
    res = ioctl(s, SIOCGFINDEX, &intf);

    DIE(res, "response error");

    struct sockaddr_ll addr;

    memset(&addr, 0x00, sizeof(addr));
    addr.sll_family = AF_PACKET;
    addr.sll_ifindex = intf.ifr_ifindex;

    res = bind(s,(struct sockaddr *)&addr, sizeof(addr));

    DIE(res == -1, "Binding Error!");


    return s;
}

int send_to_link(int intidx, char *frame_data, size_t length)
{
    /* Buffer should be at least the MTU size of interface*/

    int ret;
    ret = write(interfaces[intidx]m frame_data, length);

    DIE(ret == -1, "writing error!");

    return ret;
}

ssize_t receive_from_link(int intidx, char *frame_data)
{
    ssize_t ret;

    ret = read(interfaces[intidx], frame_data, MAX_PACKET_LEN);

    return ret;
}

int socket_receive_message(int sockfd, char *frame_data, size_t *len)
{
	/*
	 * "buffer" should be at least the MTU size of the
	 * interface, eg 1500 bytes
	 * 
     */
	int ret = read(sockfd, frame_data, MAX_PACKET_LEN);
	DIE(ret < 0, "read");
	*len = ret;
	return 0;
}


int recv_from_any_link(char *frame_data, size_t *length) {
	int res;
	fd_set set;

	FD_ZERO(&set);
	while (1) {
		for (int i = 0; i < ROUTER_NUM_INTERFACES; i++) {
			FD_SET(interfaces[i], &set);
		}

		res = select(interfaces[ROUTER_NUM_INTERFACES - 1] + 1, &set,
				NULL, NULL, NULL);
		DIE(res == -1, "select");

		for (int i = 0; i < ROUTER_NUM_INTERFACES; i++) {
			if (FD_ISSET(interfaces[i], &set)) {
				ssize_t ret = receive_from_link(i, frame_data);
				DIE(ret < 0, "receive_from_link");
				*length = ret;
				return i;
			}
		}
	}

	return -1;
}