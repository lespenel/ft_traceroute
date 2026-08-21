#ifndef CLIENT_H
# define CLIENT_H

#include <stddef.h>
#include <stdint.h>

typedef struct s_client
{
	int			sock_udp;
	int			sock_raw;

}	t_client;

struct s_options;

int		client_init(t_client *client, struct s_options *options);
void	client_clear(t_client *client);

int		client_run(t_client *c, struct s_options *o);


int	client_send(t_client *c, struct s_options *o);
int	client_recv(t_client *c, struct s_options *o);

#endif
