#ifndef OPTIONS_H
# define OPTIONS_H

#include <stddef.h>
#include <stdint.h>

#define MAX_VAL_TTL			255
#define ONE_SEC_IN_US		1000000
#define RECVTIME_US_TO		20000

#include <netdb.h>

typedef struct s_options
{
	int				max_ttl;
	int				first_ttl;
	int				numeric;
	int				max_probe;
	uint16_t		default_port;
	size_t			packet_size;
	size_t			data_size;
	size_t			wait_time_us;

	const char		*raw_host;
	struct sockaddr addr;

}	t_options;

enum	e_parse_ret
{
	PARSE_ERRROR = -1,
	PARSE_OK = 0,
	PARSE_STOP = 1,
};

enum	e_long_option
{
	NONE,
};

void	opt_init(t_options *o);
void	opt_print(t_options *o);

int		opt_parse(int argc, char * const *argv, t_options *o);
int		opt_parse_size_t(char *in, size_t *out, size_t min, size_t max);
int		opt_parse_pattern(char *optarg, int *patt_len, char *patt);
int		opt_handle(int opt, char * const *argv, t_options *o);

int		opt_help(void);
int		opt_usage(void);

#endif
