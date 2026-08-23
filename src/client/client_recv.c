#include <errno.h>
#include <stdio.h>

#include "client.h"
#include "options.h"

#define RX_BUF_LEN	    1024

static int	handle_timeout(t_client *c, t_options *o);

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

static int	handle_timeout(t_client *c, t_options *o)
{
	if (c->prob_sent == o->max_probe)
		printf("*\n");
	else
		printf("* ");
	return (0);
}
