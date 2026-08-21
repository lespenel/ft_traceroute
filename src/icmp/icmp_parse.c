#include <netinet/in.h>

#include "checksum.h"
#include "icmp.h"
#include "utils.h"

static void	icmp_get_header(const uint8_t *raw, t_icmp_header *icmp);

int	icmp_parse(const uint8_t *raw, size_t len, t_icmp_header *icmp)
{
	if (raw == NULL || icmp == NULL || len < 8)
		return (-1);

	icmp_get_header(raw, icmp);

	return (checksum_is_valid(raw, len));
}

int	icmp_parse_embedded(const uint8_t *raw, size_t len, t_icmp_header *icmp)
{
	if (raw == NULL || icmp == NULL || len < 8)
		return (-1);

	icmp_get_header(raw, icmp);
	
	return (0);
}

static void	icmp_get_header(const uint8_t *raw, t_icmp_header *icmp)
{
	icmp->type = raw[0];
	icmp->code = raw[1];
	icmp->checksum = ntohs(uint16_from_raw(raw + 2));
	icmp->id = ntohs(uint16_from_raw(raw + 4));
	icmp->seq_nb = ntohs(uint16_from_raw(raw + 6));
}
