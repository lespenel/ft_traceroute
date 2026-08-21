#include <stdio.h>

#include "icmp.h"

void	icmp_print(const t_icmp_header *icmp, size_t size)
{
	printf("ICMP: type %u, code %u, size %zu, id 0x%04x, seq 0x%04x\n",
			icmp->type, icmp->code, size, icmp->id, icmp->seq_nb);
}

static void	icmp_print_type(uint8_t type);

struct	s_icmp_type
{
	int		type;
	char	*name;
};

struct s_icmp_diag
{
	uint8_t		type;
	uint8_t		code;
	const char	*name;
};

void	icmp_print_diag(uint8_t type, uint8_t code)
{
	static const struct s_icmp_diag diags[] = {
		{ICMP_DST_UNREACHABLE, 0, "Destination Net Unreachable"},
		{ICMP_DST_UNREACHABLE, 1, "Destination Host Unreachable"},
		{ICMP_DST_UNREACHABLE, 2, "Destination Protocol Unreachable"},
		{ICMP_DST_UNREACHABLE, 3, "Destination Port Unreachable"},
		{ICMP_DST_UNREACHABLE, 4, "Fragmentation Needed"},
		{ICMP_DST_UNREACHABLE, 5, "Source Route Failed"},
		{ICMP_DST_UNREACHABLE, 6, "Network Unknown"},
		{ICMP_DST_UNREACHABLE, 7, "Host Unknown"},
		{ICMP_DST_UNREACHABLE, 8, "Host Isolated"},
		{ICMP_DST_UNREACHABLE, 9, "Destination Network Prohibited"},
		{ICMP_DST_UNREACHABLE, 10, "Destination Host Prohibited"},
		{ICMP_DST_UNREACHABLE, 11, "Network Unreachable for TOS"},
		{ICMP_DST_UNREACHABLE, 12, "Host Unreachable for TOS"},
		{ICMP_DST_UNREACHABLE, 13, "Communication Prohibited"},
		{ICMP_DST_UNREACHABLE, 14, "Precedence Violation"},
		{ICMP_DST_UNREACHABLE, 15, "Precedence Cutoff"},

		{ICMP_REDIRECT, 0, "Redirect Network"},
		{ICMP_REDIRECT, 1, "Redirect Host"},
		{ICMP_REDIRECT, 2, "Redirect Type of Service and Network"},
		{ICMP_REDIRECT, 3, "Redirect Type of Service and Host"},

		{ICMP_TIME_EXCEEDED, 0, "Time to live exceeded"},
		{ICMP_TIME_EXCEEDED, 1, "Fragment reassembly time exceeded"},
	};
	static const size_t	len = sizeof(diags) / sizeof(diags[0]);

	for (size_t i = 0; i < len; ++i)
	{
		if (diags[i].type == type && diags[i].code == code)
		{
			printf("%s", diags[i].name);
			return;
		}
	}
	icmp_print_type(type);
	printf(" (code %u)", code);
}

static void	icmp_print_type(uint8_t type)
{
	static const struct s_icmp_type icmp_types[] = {
		{ICMP_ECHO_REPLY, "Echo Reply"},
		{ICMP_DST_UNREACHABLE, "Dest Unreachable"},
		{ICMP_SOURCE_QUENCH, "Source Quench"},
		{ICMP_REDIRECT, "Redirect"},
		{ICMP_ECHO_REQ, "Echo Request"},
		{ICMP_ROUTER_ADVERTISEMENT, "Router Advertisement"},
		{ICMP_TIME_EXCEEDED, "Time exceeded"},
		{ICMP_PARAM_PROBLEM, "Parameter Problem"},
	};
	static const size_t	len = sizeof(icmp_types) / sizeof(icmp_types[0]);

	for (size_t i = 0; i < len; ++i)
	{
		if (type == icmp_types[i].type)
		{
			printf("%s", icmp_types[i].name);
			return ;
		}
	}
	printf("Unknown ICMP type");
}
