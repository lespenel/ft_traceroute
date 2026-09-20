#include <errno.h>
#include <stdio.h>

#include "client.h"
#include "options.h"
#include "utils.h"

#define RX_BUF_LEN	    1024

static int     handle_timeout(t_client *c, t_options *o);

int	client_recv(t_client *c, t_options *o)
{
	uint8_t		buffer[RX_BUF_LEN] = {};
	ssize_t		received;

	errno = 0;
	received = recvfrom(c->sock_raw, buffer, RX_BUF_LEN, 0, NULL, NULL);
	if (received == -1)
	{
		if (errno == EAGAIN || errno == EWOULDBLOCK)
			return (handle_timeout(c, o));
		perror("recv");
		return (ERROR);
	}
	if (received)
	{
		c->curr_rtt = (get_time_us() - c->prob_sent_time) / 1000.;
		if (handle_timeout(c, o) != IDLE)
			return (DONE);
		return (handle_packet(c, o, buffer, received));
	}
	return (IDLE);
}

static int     handle_timeout(t_client *c, t_options *o)
{
	if (time_elapsed_us(c->prob_sent_time) >= o->wait_time_us)
	{
		printf("*");
		return (DONE);
	}
	return (IDLE);
}
