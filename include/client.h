#ifndef CLIENT_H
# define CLIENT_H

#include <stddef.h>
#include <stdint.h>

#define SRC_PORT_BASE		32768

#define IP_HEADER_LEN		20
#define UDP_HEADER_LEN		8
#define ICMP_HEADER_LEN		8

#define DATA_MAX			65000

typedef enum e_status
{
	STOP,
	RUNNING,
}	t_status;

enum e_recv_state
{
	ERROR = -1,
	IDLE,
	DONE,
};

typedef struct s_client
{
	int			sock_udp;
	int			sock_raw;

	char		tx_buf[DATA_MAX];

	uint8_t		status;
	uint16_t	bind_port;

	uint32_t	last_reply_addr;
	int			prob_sent;
	uint64_t	prob_sent_time;
	uint16_t	prob_current_port;
	double		curr_rtt;
}	t_client;

struct s_options;

int		client_init(t_client *client, struct s_options *options);
void	client_clear(t_client *client);
void	client_reset(t_client *c);

int		client_run(t_client *c, struct s_options *o);

int	handle_packet(t_client *c, struct s_options *o, const uint8_t *r, size_t rl);

int	client_send(t_client *c, struct s_options *o);
int	client_recv(t_client *c, struct s_options *o);

#endif
