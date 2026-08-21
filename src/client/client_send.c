#include <netinet/in.h>
#include <stdio.h>
#include <string.h>
#include <sys/socket.h>

#include "client.h"
#include "options.h"

#define DATA_SIZE 256

int	client_send(t_client *c, t_options *o)
{
	uint8_t	data[DATA_SIZE];

	memset(data, 0, sizeof(data));

	struct	sockaddr_in *a = (struct sockaddr_in *)o->addr.ai_addr;
	a->sin_port = htons(o->default_port);
	if (sendto(c->sock_udp, data, DATA_SIZE, 0,
				(struct sockaddr *)a, sizeof(struct sockaddr_in)) < 0)
	{
		perror("sendto");
		return (-1);
	}
	(void)o;
	(void)c;
	return (0);
}
