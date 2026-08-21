#ifndef IP_H
# define IP_H

#include <stdint.h>
#include <stddef.h>

typedef struct s_ip_header
{
	uint8_t		version;
	uint8_t		internal_header_len;
	uint8_t		tos;
	uint16_t	total_length;
	uint16_t	identification;
	uint8_t		flags;
	uint16_t	fragment_offset;
	uint8_t		ttl;
	uint8_t		protocol;
	uint16_t	header_checksum;
	uint32_t	src_ip;
	uint32_t	dst_ip;

	size_t		header_len;
	size_t		payload_len;
}	t_ip_header;

int		ip_header_parse(const uint8_t *raw, size_t len, t_ip_header *ip);
int		ip_header_parse_embedded(const uint8_t *raw, size_t len, t_ip_header *ip);
void	ip_header_print(t_ip_header *ip);

void	iptoa(uint32_t ip, char *out);

#endif
