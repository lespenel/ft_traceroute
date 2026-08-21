#include "client.h"
#include "options.h"

int	client_run(t_client *c, t_options *o)
{
	int	rx_ret;

	if (client_send(c, o) < 0)
		return (-1);
	rx_ret = client_recv(c, o);
	if (rx_ret == -1)
		return (-1);
	return (0);
}
