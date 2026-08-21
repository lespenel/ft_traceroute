#include <errno.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#include "client.h"
#include "options.h"

static int	set_sockopts(t_options *o, int sock_fd);
static int	set_ttl(int sock_fd, int ttl);

int	client_init(t_client *c, t_options *o)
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

	if (set_sockopts(o, c->sock_udp) < 0)
	{
		close(c->sock_udp);
		close(c->sock_raw);
		return (-1);
	}

	return (0);
}

static int	set_sockopts(t_options *o, int sock_fd)
{
	if (o->first_ttl > 0 && set_ttl(sock_fd, o->first_ttl) < 0)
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
