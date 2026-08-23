#include <stdio.h>

#include "client.h"
#include "options.h"
#include "utils.h"

int	client_send(t_client *c, t_options *o)
{
	struct sockaddr_in	*a = (struct sockaddr_in *)&o->addr;

	a->sin_port = htons(c->prob_current_port);

	if (sendto(c->sock_udp, c->tx_buf, o->data_size, 0, &o->addr,
				sizeof(struct sockaddr_in)) < 0)
	{
		perror("sendto");
		return (-1);
	}
	c->prob_sent_time = get_time_us();
	return (0);
}
