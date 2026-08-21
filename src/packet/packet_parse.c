#include <netinet/in.h>

#include "icmp.h"
#include "ip.h"
#include "packet.h"

int	packet_parse(const uint8_t *raw, size_t len, t_packet *packet)
{
	const uint8_t	*icmp_raw;

	if (raw == NULL || packet == NULL)
		return (-1);

	packet->raw = raw;
	packet->raw_len = len;

	if (ip_header_parse(raw, len, &packet->ip) == -1)
		return (-1);
	if (packet->ip.protocol != IPPROTO_ICMP)
		return (-1);
	icmp_raw = raw + packet->ip.header_len;
	if (icmp_parse(icmp_raw, packet->ip.payload_len, &packet->icmp) == -1)
		return (-1);
	packet->payload = icmp_raw;

	return (0);
}

int	packet_parse_embedded(const uint8_t *raw, size_t len, t_packet *packet)
{
	const uint8_t	*icmp_raw;

	if (raw == NULL || packet == NULL)
		return (-1);

	packet->raw = raw;
	packet->raw_len = len;

	if (ip_header_parse_embedded(raw, len, &packet->ip) == -1)
		return (-1);
	if (packet->ip.protocol != IPPROTO_ICMP)
		return (-1);
	icmp_raw = raw + packet->ip.header_len;
	if (icmp_parse_embedded(icmp_raw, packet->ip.payload_len, &packet->icmp) == -1)
		return (-1);
	packet->payload = icmp_raw;

	return (0);
}
