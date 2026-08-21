#include <netinet/in.h>
#include <stdio.h>

#include "ip.h"

void	ip_header_print(t_ip_header *ip)
{
	char	src_ip[INET_ADDRSTRLEN] = {};
	char	dst_ip[INET_ADDRSTRLEN] = {};
	
	printf("Vr HL TOS  Len   ID Flg  off TTL Pro  cks      Src\tDst\tData\n");
	printf(" %1x  %1x  %02x", ip->version, ip->internal_header_len, ip->tos);
	printf(" %04x %04x", ip->total_length, ip->identification);
	printf("   %1x %04x", ip->flags, ip->fragment_offset);
	printf("  %02x  %02x %04x", ip->ttl, ip->protocol, ip->header_checksum);

	iptoa(ip->src_ip, src_ip);
	iptoa(ip->dst_ip, dst_ip);

	printf (" %s ", src_ip);
	printf (" %s \n", dst_ip);
}
