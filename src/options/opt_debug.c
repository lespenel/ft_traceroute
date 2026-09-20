#include "options.h"

#include <arpa/inet.h>
#include <netinet/in.h>
#include <stdio.h>
#include <sys/socket.h>

//debug
void opt_print(t_options *o)
{
	printf("first_ttl          %d\n", o->first_ttl);
	printf("ttl_max            %d\n", o->max_ttl);
	printf("host               %s\n", o->raw_host);
	printf("max_probe          %d\n", o->max_probe);
	printf("wait_time_us       %zu\n", o->wait_time_us);
	printf("data_size          %zu\n", o->data_size);

	struct sockaddr_in	*addr = (struct sockaddr_in *)&o->addr;

	if (o->raw_host == NULL)
		return ;

	char	str_addr[INET_ADDRSTRLEN];
	if (inet_ntop(AF_INET, &addr->sin_addr,
				str_addr, INET_ADDRSTRLEN) == NULL)
		printf("resolved addr: NULL\n");
	else
		printf("resolved addr: %s\n", str_addr);
}
