#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>
#include <unistd.h>

#include "client.h"
#include "options.h"

static int	set_dtg_sockopts(t_options *o, int sock_fd);
static int	set_raw_sockopts(t_options *o, int sock_fd);
static int	set_ttl(int sock_fd, int ttl);
static int	set_rcvtime(int sock_fd, long int sec, long int usec);
static void	fill_data_buf(void *s, size_t n);
static int	init_sockets(t_client *c, t_options *o);

int	client_init(t_client *c, t_options *o)
{
	struct sockaddr_in a;

	if (init_sockets(c, o) < 0)
		return (-1);

	c->bind_port = SRC_PORT_BASE | (uint16_t)getpid();

	a.sin_family = AF_INET;
	a.sin_addr.s_addr = INADDR_ANY;
	a.sin_port = htons(c->bind_port);
	if (bind(c->sock_udp, (struct sockaddr *)&a, sizeof(struct sockaddr_in)) < 0)
	{
		close(c->sock_udp);
		close(c->sock_raw);
		perror("bind");
		return (-1);
	}
	memset(c->tx_buf, 0, sizeof(c->tx_buf));
	fill_data_buf(c->tx_buf, o->data_size);
	c->prob_current_port = o->default_port;
	c->status = RUNNING;
	client_reset(c);
	return (0);
}

static int	init_sockets(t_client *c, t_options *o)
{
	c->sock_raw = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (c->sock_raw == -1)
	{
		if (errno == EACCES || errno == EPERM)
			fprintf(stderr, "ft_traceroute: raw socket: permission denied\n");
		else
			perror("socket");
		return (-1);
	}
	c->sock_udp = socket(AF_INET, SOCK_DGRAM, 0);
	if (c->sock_udp == -1)
	{
		close(c->sock_raw);
		perror("socket");
		return (-1);
	}

	if (set_raw_sockopts(o, c->sock_raw) < 0 ||
			set_dtg_sockopts(o, c->sock_udp) < 0)
	{
		close(c->sock_udp);
		close(c->sock_raw);
		return (-1);
	}
	return (0);
}

static void	fill_data_buf(void *s, size_t n)
{
	size_t i = 0;
	size_t j = 0x40;

	while (i < n)
	{
		// 40 to 7F
		((unsigned char *)s)[i] = j;
		j = (j + 1) % 0x40 + 0x40;
		++i;
	}
}

void	client_reset(t_client *c)
{
	c->last_reply_addr = 0;
	c->prob_sent = 0;
	c->prob_sent_time = 0;
}

static int	set_dtg_sockopts(t_options *o, int sock_fd)
{
	if (o->first_ttl > 0 && set_ttl(sock_fd, o->first_ttl) < 0)
		return (-1);
	return (0);
}

static int	set_raw_sockopts(t_options *o, int sock_fd)
{
	(void)o;
	if (set_rcvtime(sock_fd, 0, RECVTIME_US_TO) < 0)
		return (-1);
	return (0);
}

static int	set_ttl(int sock_fd, int ttl)
{
	if (setsockopt(sock_fd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0)
	{
		perror("setsockopt IP_TTL");
		return (-1);
	}
	return (0);
}

static int	set_rcvtime(int sock_fd, long int sec, long int usec)
{
	struct	timeval	rx_to;

	rx_to.tv_sec = sec;
	rx_to.tv_usec = usec;

	if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &rx_to, sizeof(rx_to)) < 0)
	{
		perror("setsockopt SO_RCVTIMEO");
		return (-1);
	}
	return (0);
}
