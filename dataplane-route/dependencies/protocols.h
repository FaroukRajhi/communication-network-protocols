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
}