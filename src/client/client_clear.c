#include <unistd.h>

#include "client.h"

void	client_clear(t_client *client)
{
	close(client->sock_fd);
}
