#include <stdio.h>

#include "client.h"
#include "options.h"

#define TRACEROUTE_EXIT_CODE	2

int	main(int argc, char **argv)
{
	t_client	client;
	t_options	options;
	int			parse_ret;

	if (setvbuf(stdout, NULL, _IONBF, 0) < 0)
		return (TRACEROUTE_EXIT_CODE);

	opt_init(&options);
	parse_ret = opt_parse(argc, argv, &options);
	// opt_print(&options); //debug
	if (parse_ret == PARSE_ERRROR)
		return (TRACEROUTE_EXIT_CODE);
	if (parse_ret == PARSE_STOP)
		return (0);

	if (client_init(&client, &options) != 0)
		return (TRACEROUTE_EXIT_CODE);

	if (client_run(&client, &options) != 0)
	{
		client_clear(&client);
		return (TRACEROUTE_EXIT_CODE);
	}

	client_clear(&client);
	return (0);
}
