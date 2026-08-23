#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "client.h"
#include "options.h"
#include "packet.h"

#define ICMP_HEADER_LEN 8
#define RX_BUF_LEN	    1024

static int	handle_packet(t_client *c, t_options *o,
		const uint8_t *raw, size_t raw_len);

static int	print_error_pkt(t_client *c, t_options *o, t_packet *pkt);
static int	handle_timeout(t_client *c, t_options *o);

#include "utils.h"
int	client_recv(t_client *c, t_options *o)
{
	uint8_t		buffer[RX_BUF_LEN] = {};
	ssize_t		received;

	errno = 0;
	received = recvfrom(c->sock_raw, buffer, RX_BUF_LEN, 0, NULL, NULL);
	if (received == -1)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK || errno == EINTR)
			return (handle_timeout(c, o));
		perror("recv");
		return (-1);
	}
	if (received)
	{
		c->prob_recv++;
		return (handle_packet(c, o, buffer, received));
	}
	return (0);
}

static int	handle_packet(t_client *c, t_options *o,
		const uint8_t *raw, size_t raw_len)
{
	t_packet	pkt;

	(void)c;
	(void)o;
	if (packet_parse(raw, raw_len, &pkt) == -1)
	{
		return (0);
	}
	//debug
	// icmp_print_diag(pkt.icmp.type, pkt.icmp.code);
	switch (pkt.icmp.type)
	{
		case ICMP_DST_UNREACHABLE:
		case ICMP_TIME_EXCEEDED:
			if (pkt.icmp.type == ICMP_DST_UNREACHABLE && pkt.icmp.code == 3)
				c->status = STOP;
			if (print_error_pkt(c, o, &pkt) < 0)
				return (-1);
			return (0);
	}
	return (0);
}

static int	handle_timeout(t_client *c, t_options *o)
{
	if (c->prob_sent == 1)
		printf("*");
	else if (c->prob_sent == o->max_probe)
		printf(" *\n");
	else
		printf(" *");
	return (0);
}

int	print_hop_name(t_client *c, t_packet *pkt, uint8_t numeric)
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
	if (c->prob_sent > 1)
		printf(" ");
	if (ret != 0)
		printf("%s (%s) ", src_ip, src_ip);
	else
		printf("%s (%s) ", host, src_ip);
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
