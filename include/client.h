#ifndef CLIENT_H
# define CLIENT_H

#include <stddef.h>
#include <stdint.h>

typedef struct s_client
{
	int			sock_fd;

}	t_client;

struct s_options;
struct sockaddr;

int		client_init(t_client *client, struct s_options *options);
void	client_clear(t_client *client);

#endif
