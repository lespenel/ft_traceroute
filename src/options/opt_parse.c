#include <getopt.h>

#include "options.h"

static int	parse_host(int argc, char * const *argv, t_options *o);

/**
 * @return -1 if error, 0 if ok, 1 if ok and need to exit the progam 
 */
int	opt_parse(int argc, char * const *argv, t_options *o)
{
	static const struct option long_op[] = {
		{"help", no_argument, NULL, 'h'},
		{"max-hops", required_argument, NULL, 'm'},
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
	return (parse_host(argc, argv, o));
}

static int	parse_host(int argc, char * const *argv, t_options *o)
{
	if (optind < argc)
		o->host = *(argv + optind);

	if (o->host == NULL)
		return (opt_help());

	return (PARSE_OK);
}
