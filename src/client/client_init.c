#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>
#include <unistd.h>

#include "client.h"
#include "options.h"

static int	set_ttl(int sock_fd, int ttl);
// static int	set_rcvtime(int sock_fd, long int sec, long int usec);
// static int	set_broadcast(int sock_fd);

int	client_init(t_client *c, t_options *o)
{
	c->sock_fd = socket(AF_INET, SOCK_RAW, IPPROTO_ICMP);
	if (c->sock_fd == -1)
	{
		perror("socket");
		return (-1);
	}

	//sockopt
	if (set_ttl(c->sock_fd, o->first_ttl) < 0)
		return (-1);
	// if (set_rcvtime(c->sock_fd, 0, 20) < 0)
	// 	return (-1);
	// if (set_broadcast(c->sock_fd) < 0)
	// 	return (-1);

	return (0);
}

static int	set_ttl(int sock_fd, int ttl)
{
	if (setsockopt(sock_fd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0)
	{
		perror("setsockopt IP_TTL");
		close(sock_fd);
		return (-1);
	}
	return (0);
}

// static int	set_rcvtime(int sock_fd, long int sec, long int usec)
// {
// 	struct	timeval	rx_to;
//
// 	rx_to.tv_sec = sec;
// 	rx_to.tv_usec = usec;
//
// 	if (setsockopt(sock_fd, SOL_SOCKET, SO_RCVTIMEO, &rx_to, sizeof(rx_to)) < 0)
// 	{
// 		perror("setsockopt SO_RCVTIMEO");
// 		close(sock_fd);
// 		return (-1);
// 	}
// 	return (0);
// }
//
// static int	set_broadcast(int sock_fd)
// {
// 	int one = 1;
//
// 	if (setsockopt(sock_fd, SOL_SOCKET, SO_BROADCAST, &one, sizeof(one)) < 0)
// 	{
// 		perror("setsockopt SO_BROADCAST");
// 		close(sock_fd);
// 		return (-1);
// 	}
// 	return (0);
// }
