#include <getopt.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

#include "options.h"

static int	parse_host(int argc, char * const *argv, t_options *o);
static int	resolve_host(const char *ip, struct addrinfo *out_addr);

/**
 * @return -1 if error, 0 if ok, 1 if ok and need to exit the progam 
 */
int	opt_parse(int argc, char * const *argv, t_options *o)
{
	static const struct option long_op[] = {
		{"help", no_argument, NULL, 'h'},
		{"max-hops", required_argument, NULL, 'm'},
		{"first", required_argument, NULL, 'f'},
		{0, 0, 0, 0}
	};
	int	opt;
	int	ret;

	opterr = 0;
	while ((opt = getopt_long(argc, argv, "hm:f:", long_op, NULL)) != -1)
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
		o->raw_host = *(argv + optind);

	if (o->raw_host == NULL)
	{
		if (optind == 1)
			return (opt_help());
		fprintf(stderr, "Specify \"host\" missing argument.\n");
		return (PARSE_ERRROR);
	}

	if (resolve_host(o->raw_host, &o->addr) != 0)
	{
		fprintf(stderr, "Cannot handle \"host\" cmdline arg \
				`%s' on position 1 (argc %d)\n", argv[optind], optind);
		return (PARSE_ERRROR);
	}

	return (PARSE_OK);
}

static int	resolve_host(const char *ip, struct addrinfo *out_addr)
{
	struct	addrinfo	hints;
	struct	addrinfo	*addr;
	int					ret;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_RAW;
	hints.ai_protocol = IPPROTO_ICMP;

	ret = getaddrinfo(ip, 0, &hints, &addr);
	if (ret != 0)
	{
		fprintf(stderr, "%s: %s\n", ip, gai_strerror(ret));
		return (-1);
	}
	memcpy(out_addr, addr, sizeof(*addr));
	freeaddrinfo(addr);
	out_addr->ai_next = NULL;
	return (0);
}
