#include "client.h"
#include "options.h"

int	main(int argc, char **argv)
{
	t_client	client;
	t_options	options;
	int			parse_ret;

	opt_init(&options);
	parse_ret = opt_parse(argc, argv, &options);
	opt_print(&options); //debug
	if (parse_ret == PARSE_ERRROR)
		return (1);
	if (parse_ret == PARSE_STOP)
		return (0);

	if (client_init(&client, &options) != 0)
		return (-1);

	client_clear(&client);
	return (0);
}
