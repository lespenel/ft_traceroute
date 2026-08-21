#include "client.h"
#include "options.h"

#include "stdio.h"
#include <netinet/in.h>

static int	set_ttl(int sock_fd, int ttl)
{
	if (setsockopt(sock_fd, IPPROTO_IP, IP_TTL, &ttl, sizeof(ttl)) < 0)
	{
		perror("setsockopt IP_TTL");
		return (-1);
	}
	return (0);
}

#define NB_OF_PROBES 3
int	print_header(t_client *c, t_options *o);

int	client_run(t_client *c, t_options *o)
{
	int	rx_ret;
	int	curr_ttl = o->first_ttl;
	int	hop_cnt = 0;

	print_header(c, o);
	while (hop_cnt < o->max_ttl)
	{
		if (set_ttl(c->sock_udp, curr_ttl) < 0)
			return (-1);
		client_reset(c);
		printf(" %d  ", hop_cnt);
		while (c->prob_sent < o->max_probe)
		{
			if (client_send(c, o) < 0)
				return (-1);
			c->prob_sent++;
			rx_ret = client_recv(c, o);
			if (rx_ret == -1)
				return (-1);
			c->prob_current_port++;
		}
		++hop_cnt;
		++curr_ttl;
	}
	return (0);
}

#include <arpa/inet.h>

int	print_header(t_client *c, t_options *o)
{
	(void)c;
	char	str_ip[INET_ADDRSTRLEN];
	struct sockaddr_in	*addr = (struct sockaddr_in *)&o->addr;

	if (inet_ntop(AF_INET, &addr->sin_addr, str_ip, INET_ADDRSTRLEN) == NULL)
		return (-1);

	printf("traceroute to %s (%s), %d hops max, %zu byte packets\n",
			o->raw_host, str_ip, o->max_ttl, o->data_size);
	return (0);
}
