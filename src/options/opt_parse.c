#include <getopt.h>
#include <stdio.h>

#include "options.h"

static int	parse_hosts(int argc, char * const *argv, t_options *o);

/**
 * @return -1 if error, 0 if ok, 1 if ok and need to exit the progam 
 */
int	opt_parse(int argc, char * const *argv, t_options *o)
{
	static const struct option long_op[] = {
		{"help", no_argument, NULL, 'h'},
		{"max_ttl", required_argument, NULL, 'm'},
		{0, 0, 0, 0}
	};
	int	opt;
	int	ret;

	while ((opt = getopt_long(argc, argv, "hm:", long_op, NULL)) != -1)
	{
		ret = opt_handle(opt, argv, o);
		if (ret != PARSE_OK)
			return (ret);
	}
	return (parse_hosts(argc, argv, o));
}

static int	parse_hosts(int argc, char * const *argv, t_options *o)
{
	if (optind < argc)
		o->hosts = *(argv + optind);
	if (o->hosts == NULL)
	{
		fprintf(stderr, "ft_traceroute: missing host operand\n");
		return (PARSE_ERRROR);
	}
	opt_print(o);
	return (PARSE_OK);
}
