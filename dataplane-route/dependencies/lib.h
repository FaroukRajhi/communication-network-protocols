#ifndef _SKEL_H_
#define _SKEL_H_

#include <unistd.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

#define ETHERTYPE_IP		0x0800	/* IPv4 protocol */
#define ETHERTYPE_ARP       0x0806 /* ARP protocol*/
#define MAX_PACKET_LEN 1600
#define ROUTER_NUM_INTERFACES 3

/*
interface : output interface index.
frame_data : region of memory in which the data will be copied; should have at least MAX_PACKET_LEN bytes allocated.
length : total number of received bytes
*/
int send_to_link(int interface, char *frame_data, size_t length); // Send a packet on a specific interface

int recv_from_any_link(char *frame_data, size_t length); /* receiving a packet*/

/*route table entry*/

struct route_table_entry
{
    uint32_t prefix;
    uint32_t next_hop;
    uint32_t mask;
    int interface;
} __attribute__((packed));

/*ARP Table*/

struct arp_table_entry
{
    uint32_t ip;
    uint8_t mac[6];
};


char *get_interface_ip(int interface);


uint16_t checksum(uint16_t *data, size_t length); /* compute the checksum of an IP header*/


int hwaddr_aton(const char *txt, uint8_t *addr); /* convert ASCII string to MAC address */


int read_rtable(const char *path, struct route_table_entry *rtable);


int parse_arp_table(char *path, struct arp_table_entry *arp_table);


void init(int argc, char *argv[]);


#define DIE(condition, message, ...) \
	do { \
		if ((condition)) { \
			fprintf(stderr, "[(%s:%d)]: " # message "\n", __FILE__, __LINE__, ##__VA_ARGS__); \
			perror(""); \
			exit(1); \
		} \
	} while (0)

#endif /* _SKEL_H_ */