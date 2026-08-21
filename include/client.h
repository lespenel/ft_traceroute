#ifndef CLIENT_H
# define CLIENT_H

#include <stddef.h>
#include <stdint.h>

#define DATA_MAX			65000

typedef struct s_client
{
	int			sock_udp;
	int			sock_raw;

	char		tx_buf[DATA_MAX];

	int			prob_has_reply;
	int			prob_sent;
	uint64_t	prob_sent_time;
	uint16_t	prob_current_port;
}	t_client;

struct s_options;

int		client_init(t_client *client, struct s_options *options);
void	client_clear(t_client *client);
void	client_reset(t_client *c);

int		client_run(t_client *c, struct s_options *o);

int	client_send(t_client *c, struct s_options *o);
int	client_recv(t_client *c, struct s_options *o);

#endif
