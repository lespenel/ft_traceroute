#include <getopt.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>

#include "client.h"
#include "options.h"

static int	parse_host(int argc, char * const *argv, t_options *o);
static int	resolve_host(const char *ip, struct sockaddr *out_addr);
static int	parse_packet_len(int argc, char * const *argv, t_options *o);

/**
 * @return -1 if error, 0 if ok, 1 if ok and need to exit the progam 
 */
int	opt_parse(int argc, char * const *argv, t_options *o)
{
	static const struct option long_op[] = {
		{"help", no_argument, NULL, 'h'},
		{"max-hops", required_argument, NULL, 'm'},
		{"first", required_argument, NULL, 'f'},
		{"queries", required_argument, NULL, 'q'},
		{"numeric", no_argument, NULL, 'n'},
		{"wait", required_argument, NULL, 'w'},
		{0, 0, 0, 0}
	};
	int	opt;
	int	ret;

	opterr = 0;
	while ((opt = getopt_long(argc, argv, "hnm:f:q:w:", long_op, NULL)) != -1)
	{
		ret = opt_handle(opt, argv, o);
		if (ret != PARSE_OK)
			return (ret);
	}
	if (parse_host(argc, argv, o) != PARSE_OK)
		return (PARSE_ERRROR);
	return (parse_packet_len(argc, argv, o));
}

static int	parse_host(int argc, char * const *argv, t_options *o)
{
	if (optind < argc)
		o->raw_host = argv[optind];

	if (o->raw_host == NULL)
	{
		if (optind == 1)
			return (opt_help());
		fprintf(stderr, "Specify \"host\" missing argument.\n");
		return (PARSE_ERRROR);
	}

	if (resolve_host(o->raw_host, &o->addr) != 0)
	{
		fprintf(stderr, "Cannot handle \"host\" cmdline arg `%s' on position 1 (argc %d)\n", argv[optind], optind);
		return (PARSE_ERRROR);
	}
	++optind;
	return (PARSE_OK);
}

static int	resolve_host(const char *ip, struct sockaddr *out_addr)
{
	struct	addrinfo	hints;
	struct	addrinfo	*addr;
	int					ret;

	memset(&hints, 0, sizeof(struct addrinfo));
	hints.ai_family = AF_INET;
	hints.ai_socktype = SOCK_RAW;
	hints.ai_protocol = IPPROTO_UDP;

	ret = getaddrinfo(ip, 0, &hints, &addr);
	if (ret != 0)
	{
		fprintf(stderr, "%s: %s\n", ip, gai_strerror(ret));
		return (-1);
	}
	memcpy(out_addr, addr->ai_addr, sizeof(struct sockaddr));
	freeaddrinfo(addr);
	return (0);
}

static int	parse_packet_len(int argc, char * const *argv, t_options *o)
{
	if (optind >= argc)
		return (PARSE_OK);

	if (opt_parse_size_t(argv[optind], &o->packet_size, 0, 65000) != PARSE_OK)
		return (PARSE_ERRROR);

	if (o->packet_size < (IP_HEADER_LEN + UDP_HEADER_LEN))
		o->packet_size = IP_HEADER_LEN + UDP_HEADER_LEN;

	o->data_size = o->packet_size - IP_HEADER_LEN - UDP_HEADER_LEN;
	return (0);
}
