#include <stdio.h>

#include "client.h"
#include "options.h"

#define RX_BUF_LEN	1024

static int	handle_packet(t_client *c, t_options *o,
		const uint8_t *raw, size_t raw_len);

int	client_recv(t_client *c, t_options *o)
{
	uint8_t		buffer[RX_BUF_LEN] = {};
	ssize_t		received;

	received = recvfrom(c->sock_raw, buffer, RX_BUF_LEN, 0, NULL, NULL);
	if (received == -1)
	{
		perror("recv");
		return (-1);
	}
	if (received == 0)
		return (0);
	return (handle_packet(c, o, buffer, received));
}

static int	handle_packet(t_client *c, t_options *o,
		const uint8_t *raw, size_t raw_len)
{
	printf("RX ONE\n");
	(void)c;
	(void)o;
	(void)raw;
	(void)raw_len;
	return (0);
}
