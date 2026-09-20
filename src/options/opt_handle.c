#include <getopt.h>
#include <stddef.h>
#include <string.h>
#include <stdio.h>
#include <errno.h>
#include <stdlib.h>

#include "options.h"

static int	parse_ttl_max(char *optarg, int *ttl_max);
static int	parse_first_ttl(char *optarg, int *first_ttl);
static int	parse_nqueries(char *optarg, int *nequeries);
static int	parse_wait_time(char *optarg, size_t *wait_time_us);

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

		case 'w':
			return (parse_wait_time(optarg, &o->wait_time_us));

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

static int	parse_wait_time(char *optarg, size_t *wait_time_us)
{
	double	val;
	char	*endptr;

	errno = 0;
	val = strtod(optarg, &endptr);
	if (errno || *endptr != '\0')
	{
		if (*endptr != '\0')
			fprintf(stderr, "ft_traceroute: invalid value (`%s' near `%s')\n", optarg, endptr);
		else
			fprintf(stderr, "ft_traceroute: invalid value `%s': %s\n", optarg, strerror(errno));
		return (PARSE_ERRROR);
	}
	if (val != val)
	{
		fprintf(stderr, "ft_traceroute: invalid value (`%s')\n", optarg);
		return (PARSE_ERRROR);
	}
	if (val > (double)SIZE_MAX / ONE_SEC_IN_US)
	{
		fprintf(stderr, "ft_traceroute: option value too big: %s\n", optarg);
		return (PARSE_ERRROR);
	}
	if (val < 0)
	{
		fprintf(stderr, "ft_traceroute: option value too small: %s\n", optarg);
		return (PARSE_ERRROR);
	}
	*wait_time_us = val * ONE_SEC_IN_US;
	if (*wait_time_us < (RECVTIME_US_TO))
	{
		fprintf(stderr, "ft_traceroute: option value too small: %s\n", optarg);
		return (PARSE_ERRROR);
	}
	return (PARSE_OK);
}
