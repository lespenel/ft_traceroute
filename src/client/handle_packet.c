#include <stdio.h>
#include <string.h>

#include "client.h"
#include "icmp.h"
#include "ip.h"
#include "options.h"
#include "packet.h"

static int	is_my_packet(t_client *c, t_packet *pkt, const uint8_t *raw);
static int	print_cur_probe(t_client *c, t_options *o, t_packet *pkt);
static int	print_hop_name(t_packet *pkt, uint8_t numeric);

int	handle_packet(t_client *c, t_options *o, const uint8_t *raw, size_t raw_len)
{
	t_packet	pkt;

	if (packet_parse(raw, raw_len, &pkt) == -1)
		return (IDLE);

	if (pkt.icmp.type == ICMP_TIME_EXCEEDED
			|| pkt.icmp.type == ICMP_DST_UNREACHABLE)
	{
		if (is_my_packet(c, &pkt, raw) == 0)
			return (IDLE);
		if (print_cur_probe(c, o, &pkt) < 0)
			return (-1);
		if (pkt.icmp.type == ICMP_DST_UNREACHABLE)
		{
			c->status = STOP;
			if (pkt.icmp.code == 3)
				return (DONE);
			if (pkt.icmp.code == 0)
				printf(" !N");
			else if (pkt.icmp.code == 1)
				printf(" !H");
			else if (pkt.icmp.code == 2)
				printf(" !P");
			else
				printf(" !%d", pkt.icmp.code);
		}
	}
	return (DONE);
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
	uint16_t	dst_port;

	memcpy(&src_port, raw + emb_off + emb_ip.header_len, sizeof(uint16_t));
	memcpy(&dst_port, raw + emb_off + emb_ip.header_len + 2, sizeof(uint16_t));

	/* The src_port should match our otherwise the packet is for another process 
	 * The dst_port should match our otherwise the packet is from a previous probe
	 * */
	if (ntohs(src_port) != c->bind_port)
		return (0);
	if (ntohs(dst_port) != c->prob_current_port)
		return (0);
	return (1);
}

static int	print_cur_probe(t_client *c, t_options *o, t_packet *pkt)
{
	if (c->last_reply_addr != pkt->ip.src_ip)
	{
		print_hop_name(pkt, o->numeric);
		c->last_reply_addr = pkt->ip.src_ip;
	}
	printf(" %.3f ms", c->curr_rtt);
	return (0);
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
		printf("%s (%s) ", src_ip, src_ip);
	else
		printf("%s (%s) ", host, src_ip);
	return (0);
}
