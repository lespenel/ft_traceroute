#include <stddef.h>
#include <stdio.h>
#include <string.h>

#include "options.h"

struct	s_help
{
	const char	opt_short;
	const char	*opt_long;
	const char	*info;
};

#define MARGIN			6
#define MIN_SPAN		4
#define LINE_MAX_LEN	80

static void		print_entry(const struct s_help *line, size_t longest_width);
static size_t	find_longest_opt(const struct s_help *map, size_t map_len);
static void		print_footer(void);

int	opt_help(void)
{
	static const struct s_help	map[] = {
		{'h', "help", "Read this help and exit"},
		{'m', "max-hops=max_ttl", "Set the max number of hops (max TTL to be reached). Default is 30"},
		{'f', "first=first_ttl", "specifies with what TTL to start. Defaults to 1"},
		{'q', "queries=nqueries", "Set the number of probes per each hop. Default is 3"},
		{'n', "numeric", "Do not resolve IP addresses to their domain names"},
		{'w', "wait=HERE", "Wait for a probe no more than HERE (default 3)"},

	};
	const size_t				map_len = (sizeof(map) / sizeof(map[0]));
	const size_t				longest_opt = find_longest_opt(map, map_len);

	for (size_t i = 0; i < map_len; ++i)
		print_entry(&map[i], longest_opt);
	print_footer();
	return (PARSE_STOP);
}

static size_t	find_longest_opt(const struct s_help *map, size_t map_len)
{
	size_t	longest_opt = 0;
	size_t	tmp;

	for (size_t i = 0; i < map_len; ++i)
	{
		tmp = strlen(map[i].opt_long);
		if (tmp > longest_opt)
			longest_opt = tmp;
	}

	return (longest_opt);
}

void	print_info(const char *info, size_t longest_span)
{
	size_t	line_margin = longest_span + MIN_SPAN + 8;
	size_t	info_max_size = LINE_MAX_LEN - line_margin;
	size_t	len = strlen(info);

	if (len < info_max_size)
	{
		printf("%s\n", info);
		return ;
	}

	while (len > info_max_size)
	{
		printf("%.*s\n", (int)info_max_size, info);
		len -= info_max_size;
		info += info_max_size;
	}
	printf("%*s%s\n", (int)line_margin, "", info);
}

static void	print_entry(const struct s_help *line, size_t longest_span)
{
	size_t	padding;

	if (line->opt_short != 0)
		printf("  -%c  ", line->opt_short);
	else
		printf("%*s", MARGIN, "");

	if (line->opt_long != NULL)
	{
		padding = longest_span - strlen(line->opt_long) + MIN_SPAN;
		printf("--%s%*s", line->opt_long, (int)padding, " ");
	}
	print_info(line->info, longest_span);
}

static void	print_footer(void)
{
	printf("\nArguments:\n");
	printf("+%5shost%10sThe host to traceroute to\n", "", "");
	printf("%6spacketlen", "");
	printf("%5sThe full packet length (default is the length of an IP\n", "");
	printf("%20sheader plus 40). Can be ignored or increased to a minimal\n", "");
	printf("%20sallowed value\n", "");
}
