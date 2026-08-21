#ifndef ICMP_H
# define ICMP_H

#include <stdint.h>
#include <stddef.h>

typedef enum e_icmp_type
{
	ICMP_ECHO_REPLY = 0,
	ICMP_DST_UNREACHABLE = 3,
	ICMP_SOURCE_QUENCH = 4,
	ICMP_REDIRECT = 5,
	ICMP_ECHO_REQ = 8,
	ICMP_ROUTER_ADVERTISEMENT = 9,
	ICMP_ROUTER_SOLICITATION = 10,
	ICMP_TIME_EXCEEDED = 11,
	ICMP_PARAM_PROBLEM = 12,
}	t_icmp_type;

typedef struct s_icmp_header
{
	uint8_t		type;
	uint8_t		code;
	uint16_t	checksum;
	uint16_t	id;
	uint16_t	seq_nb;
}	t_icmp_header;

int		icmp_parse(const uint8_t *raw, size_t len, t_icmp_header *icmp);
int		icmp_parse_embedded(const uint8_t *raw, size_t len, t_icmp_header *icmp);
void	icmp_print(const t_icmp_header *icmp, size_t size);
void	icmp_print_diag(uint8_t type, uint8_t code);

#endif
