#include <getopt.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>

#include "options.h"

static int	parse_ttl_max(char *optarg, int *ttl_max);
static int	parse_first_ttl(char *optarg, int *first_ttl);
static int	parse_nqueries(char *optarg, int *nequeries);

int	opt_handle(int opt, char * const *argv, t_options *o)
{
	switch (opt) {
		case '?':
			fprintf(stderr, "Bad option `%s' (argc %d)\n",
					argv[optind - 1], optind - 1);
			return (PARSE_ERRROR);

		case 'h':
			return (opt_help());

		case 'm':
			return (parse_ttl_max(optarg, &o->max_ttl));

		case 'f':
			return (parse_first_ttl(optarg, &o->first_ttl));

		case 'q':
			return (parse_nqueries(optarg, &o->max_probe));

		case 'n':
			o->numeric = 1;
			return (PARSE_OK);

		default :
			return (PARSE_ERRROR);
	}
}

static int	parse_ttl_max(char *optarg, int *ttl_max)
{
	size_t	val;

	if (opt_parse_size_t(optarg, &val, 1, MAX_VAL_TTL) == PARSE_ERRROR)
		return (PARSE_ERRROR);

	*ttl_max = val;
	return (PARSE_OK);
}

static int	parse_first_ttl(char *optarg, int *first_ttl)
{
	size_t	val;

	if (opt_parse_size_t(optarg, &val, 1, MAX_VAL_TTL) == PARSE_ERRROR)
		return (PARSE_ERRROR);

	*first_ttl = val;
	return (PARSE_OK);
}


static int	parse_nqueries(char *optarg, int *nequeries)
{
	size_t	val;

	if (opt_parse_size_t(optarg, &val, 0, 10) == PARSE_ERRROR)
	{
		return (PARSE_ERRROR);
	}
	*nequeries = val;
	return (PARSE_OK);
}
