#include <unistd.h>
#include <stdint.h>


/* ARP packet from RFC 826
map a network-layer address (typically IPv4) to a link-layer hardware address (typically Ethernet MAC).
*/

struct arp_header
{
    uint16_t htype; /* hardware address format*/
    uint16_t ptype; /* protocol address format */ 
    uint16_t hlen; /* hardware address length */
    uint16_t plen; /* protocol address length */
    uint16_t op; /* APR opcode (command)*/
    uint8_t sha[6]; /* Sender hardware address*/
    uint32_t spa; /* Sender IP address*/
    uint8_t tha[6]; /* Target hardware address (MAC)*/
    uint32_t tpa; /* Target IP Address*/
} __attribute__((packed)); /* using __attribute to tell compiler to avoid add add padding bytes between the members of this struct.*/

/* Ethernet frame header */

struct eth_header
{
    uint8_t ether_dhost[6]; /* address mac destinate*/
    uint8_t ether_shost[6]; /* address mac source */
    uint16_t ether_type; /* protocol encapsulator*/
};

struct iphdr {
    // that version uses 4 bits, and ihl 4 bits
    uint8_t    ihl:4, version:4;   // we use version = 4
    uint8_t    tos;      // we don't use this, set to 0
    uint16_t   tot_len;  // total length = ipheader + data
    uint16_t   id;       // id of this packet
    uint16_t   frag_off; // we don't use fragmentation, set to 0
    uint8_t    ttl;      // Time to Live -> to avoid loops, we will decrement
    uint8_t    protocol; // don't care
    uint16_t   check;    // checksum     -> Since we modify TTL,
    //  recompute the checksum
    uint32_t   saddr;    // source address
    uint32_t   daddr;    // the destination of the packet
};

struct icmphdr
{
  uint8_t type;                /* message type */
  uint8_t code;                /* type sub-code */
  uint16_t checksum;
  union
  {
    struct
    {
      uint16_t        id;
      uint16_t        sequence;
    } echo;                        /* echo datagram */
    uint32_t        gateway;        /* gateway address */
    struct
    {
      uint16_t        __unused;
      uint16_t        mtu;
    } frag;                        /* path mtu discovery */
  } un;
};