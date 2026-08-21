#include <netinet/in.h>

#include "checksum.h"
#include "ip.h"
#include "utils.h"

static int	ip_get_header(const uint8_t *raw, t_ip_header *ip);

int	ip_header_parse(const uint8_t *raw, size_t len, t_ip_header *ip)
{
	if (raw == NULL || ip == NULL || len < 20)
		return (-1);

	if (ip_get_header(raw, ip) < 0)
		return (-1);

	ip->header_len = ip->internal_header_len * 4;
	if (len < ip->header_len)
		return (-1);
	if (ip->total_length < ip->header_len)
		return (-1);
	if (ip->total_length > len)
		return (-1);
	ip->payload_len = ip->total_length - ip->header_len;

	return (checksum_is_valid(raw, ip->header_len));
}

int	ip_header_parse_embedded(const uint8_t *raw, size_t len, t_ip_header *ip)
{
	if (raw == NULL || ip == NULL || len < 20)
		return (-1);

	if (ip_get_header(raw, ip) < 0)
		return (-1);

	ip->header_len = ip->internal_header_len * 4;
	if (len < ip->header_len)
		return (-1);
	if (ip->total_length < ip->header_len)
		return (-1);
	ip->payload_len = len - ip->header_len;

	return (0);
}

static int	ip_get_header(const uint8_t *raw, t_ip_header *ip)
{
	ip->version = raw[0] >> 4;
	ip->internal_header_len = raw[0] & 0x0F;
	if (ip->version != 4 || ip->internal_header_len < 5)
		return (-1);
	ip->tos = raw[1];
	ip->total_length = ntohs(uint16_from_raw(raw + 2));
	ip->identification = ntohs(uint16_from_raw(raw + 4));
	ip->flags = ntohs(uint16_from_raw(raw + 6)) >> 13;
	ip->fragment_offset = ntohs(uint16_from_raw(raw + 6)) & (0x1FFF);
	ip->ttl = raw[8];
	ip->protocol = raw[9];
	ip->header_checksum = ntohs(uint16_from_raw(raw + 10));
	ip->src_ip = ntohl(uint32_from_raw(raw + 12));
	ip->dst_ip = ntohl(uint32_from_raw(raw + 16));
	return (0);
}
