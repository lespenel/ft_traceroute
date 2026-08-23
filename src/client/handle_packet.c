#include <stdint.h>
#include <stdio.h>
#include <string.h>

#include "client.h"
#include "ip.h"
#include "options.h"
#include "packet.h"
#include "utils.h"

static int	is_my_packet(t_client *c, t_packet *pkt, const uint8_t *raw);
static int	print_error_pkt(t_client *c, t_options *o, t_packet *pkt);
static int	print_hop_name(t_packet *pkt, uint8_t numeric);

int	handle_packet(t_client *c, t_options *o, const uint8_t *raw, size_t raw_len)
{
	t_packet	pkt;

	if (packet_parse(raw, raw_len, &pkt) == -1)
		return (0);

	//debug
	// icmp_print_diag(pkt.icmp.type, pkt.icmp.code);
	switch (pkt.icmp.type)
	{
		case ICMP_DST_UNREACHABLE:
		case ICMP_TIME_EXCEEDED:
			if (is_my_packet(c, &pkt, raw) == 0)
				return (0);
			if (pkt.icmp.type == ICMP_DST_UNREACHABLE && pkt.icmp.code == 3)
				c->status = STOP;
			if (print_error_pkt(c, o, &pkt) < 0)
				return (-1);
	}
	return (0);
}

static int	print_error_pkt(t_client *c, t_options *o, t_packet *pkt)
{
	float us = (get_time_us() - c->prob_sent_time) / 1000.;

	if (c->prob_recv <= 1)
	{
		print_hop_name(c, pkt, o->numeric);
		c->prob_recv = 1;
	}
	if (c->prob_sent == o->max_probe)
		printf(" %.3f ms\n", us);
	else
		printf(" %.3f ms ", us);
	return (0);
}

static int	is_my_packet(t_client *c, t_packet *pkt, const uint8_t *raw)
{
	t_ip_header	emb_ip;
	size_t		emb_len;
	size_t		emb_off;

	emb_len = pkt->ip.payload_len - ICMP_HEADER_LEN;
	emb_off = pkt->ip.header_len + ICMP_HEADER_LEN;
	if (ip_header_parse_embedded(raw + emb_off, emb_len, &emb_ip) != 0)
		return (0);

	if (emb_ip.protocol != IPPROTO_UDP)
		return (0);

	uint16_t	src_port;

	memcpy(&src_port, raw + emb_off + emb_ip.header_len, sizeof(uint16_t));

	if (ntohs(src_port) != c->bind_port)
	{
		fprintf(stderr, "Packet not for me ! src_port: %u\n", src_port);
		return (0);
	}
	return (1);
}

static int	print_hop_name(t_packet *pkt, uint8_t numeric)
{
	char	src_ip[INET_ADDRSTRLEN] = {};
	char	host[NI_MAXHOST];
	int		ret = 1;

	struct	sockaddr_in addr = {};

	addr.sin_family = AF_INET;
	addr.sin_addr.s_addr = htonl(pkt->ip.src_ip);
	iptoa(pkt->ip.src_ip, src_ip);

	if (numeric == 0)
		ret = getnameinfo((struct sockaddr *)&addr, sizeof(struct sockaddr_in),
				host, NI_MAXHOST, NULL, 0, NI_NAMEREQD);
	if (ret != 0)
		printf("%s (%s)", src_ip, src_ip);
	else
		printf("%s (%s)", host, src_ip);
	return (0);
}
