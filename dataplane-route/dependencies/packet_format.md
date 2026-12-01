# Packet format (28 bytes for IPv4 over Ethernet)

Field	Size	Typical value
Hardware type (HTYPE)	2 bytes	1 (Ethernet)
Protocol type (PTYPE)	2 bytes	0x0800 (IPv4)
Hardware address length (HLEN)	1 byte	6
Protocol address length (PLEN)	1 byte	4
Operation (OPER)	2 bytes	1 = request, 2 = reply
Sender hardware address (SHA)	6 bytes	
Sender protocol address (SPA)	4 bytes	
Target hardware address (THA)	6 bytes	zeros in a request
Target protocol address (TPA)	4 bytes


