#include "options.h"
#include <stdio.h>

int	main(int argc, char **argv)
{
	t_options	options;
	int			parse_ret;

	parse_ret = opt_parse(argc, argv, &options);
	if (parse_ret == PARSE_ERRROR)
		return (1);
	if (parse_ret == PARSE_STOP)
		return (0);

	printf("ft_traceroute\n");
	return (0);
}
