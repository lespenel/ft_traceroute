#ifndef PACKET_H
# define PACKET_H

#include <stddef.h>
#include <stdint.h>

#include "ip.h"
#include "icmp.h"

typedef struct s_packet
{
	const uint8_t	*raw;
	size_t			raw_len;

	t_ip_header		ip;
	t_icmp_header	icmp;

	const uint8_t	*payload;
}	t_packet;

int		packet_parse(const uint8_t *raw, size_t len, t_packet *packet);
int		packet_parse_embedded(const uint8_t *raw, size_t len, t_packet *packet);
void	packet_print_dump(t_packet *pkt, const uint8_t *raw);

#endif
