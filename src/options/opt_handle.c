#include <getopt.h>
#include <string.h>
#include <stdio.h>

#include "options.h"

static int	parse_ttl(char *optarg, int *ttl);

int	opt_handle(int opt, char * const *argv, t_options *o)
{
	switch (opt) {
		case '?':
			fprintf(stderr, "Try 'ft_traceroute --help' for more information.\n");
			return (PARSE_ERRROR);

		case 'h':
			return (opt_help());

		case 'm':
			return (parse_ttl(optarg, &o->ttl));

		default :
			return (PARSE_ERRROR);

			(void)argv;
	}
}

static int	parse_ttl(char *optarg, int *ttl)
{
	size_t	val;

	if (opt_parse_size_t(optarg, &val, 1, MAX_TTL) == PARSE_ERRROR)
		return (PARSE_ERRROR);

	*ttl = val;
	return (PARSE_OK);
}
