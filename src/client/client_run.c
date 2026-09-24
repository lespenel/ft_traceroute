#include <stdio.h>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>

#include "client.h"
#include "options.h"

static int	set_ttl(int sock_fd, int ttl);
static int	print_header(t_client *c, t_options *o);
static int	handle_single_hop(t_client *c, t_options *o, int curr_ttl);

int	client_run(t_client *c, t_options *o)
{
	int	curr_ttl = o->first_ttl;

	if (curr_ttl > o->max_ttl)
	{
		fprintf(stderr, "first hop out of range\n");
		return (-1);
	}

	print_header(c, o);
	while (curr_ttl <= o->max_ttl && c->status == RUNNING)
	{
		if (set_ttl(c->sock_udp, curr_ttl) < 0)
			return (-1);
		client_reset(c);
		if (handle_single_hop(c, o, curr_ttl) < 0)
			return (-1);
		++curr_ttl;
	}
	return (0);
}

static int	handle_single_hop(t_client *c, t_options *o, int curr_tll)
{
	int	rcv_state;

	printf("%2d  ", curr_tll);
	while (c->prob_sent < o->max_probe)
	{
		rcv_state = IDLE;
		if (client_send(c, o) < 0)
			return (-1);
		c->prob_sent++;

		while (rcv_state == IDLE)
			rcv_state = client_recv(c, o);
		if (rcv_state == -1)
			return (-1);

		c->prob_current_port++;
		if (c->prob_sent >= o->max_probe)
			printf("\n");
		else
			printf(" ");
	}
	return (0);
}

static int	print_header(t_client *c, t_options *o)
{
	(void)c;
	char	str_ip[INET_ADDRSTRLEN];
	struct sockaddr_in	*addr = (struct sockaddr_in *)&o->addr;

	if (inet_ntop(AF_INET, &addr->sin_addr, str_ip, INET_ADDRSTRLEN) == NULL)
		return (-1);

	printf("traceroute to %s (%s), %d hops max, %zu byte packets\n",
			o->raw_host, str_ip, o->max_ttl, o->packet_size);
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
