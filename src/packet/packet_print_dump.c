#include "packet.h"
#include "utils.h"

void	packet_print_dump(t_packet *pkt, const uint8_t *raw)
{
	print_mem_dump("IP Hdr Dump:", raw, pkt->ip.header_len);
	ip_header_print(&pkt->ip);
	icmp_print(&pkt->icmp, pkt->ip.total_length - pkt->ip.header_len);
}
