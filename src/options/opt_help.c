#include <stdio.h>
#include <string.h>

#include "options.h"

struct	s_help
{
	const char	opt_short;
	const char	*opt_long;
	const char	*info;
};

#define MARGIN		6
#define MIN_WIDTH	4

static void		print_entry(const struct s_help *line, size_t longest_width);
static size_t	find_longest_opt(const struct s_help *map, size_t map_len);
static void		printf_header(void);
static void		printf_footer(void);

int	opt_help(void)
{
	static const struct s_help	map[] = {
		{'h', "help", "give this help list"},
		{'m', "max_ttl", "Set the max number of hops (max TTL to be reached). Default is 30"},
	};
	const size_t				map_len = (sizeof(map) / sizeof(map[0]));
	const size_t				longest_opt = find_longest_opt(map, map_len);

	printf_header();
	for (size_t i = 0; i < map_len; ++i)
		print_entry(&map[i], longest_opt);
	printf_footer();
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

static void	print_entry(const struct s_help *line, size_t longest_span)
{
	size_t	padding;

	if (line->opt_short != 0)
		printf("  -%c, ", line->opt_short);
	else
		printf("%*s", MARGIN, "");

	if (line->opt_long != NULL)
	{
		padding = longest_span - strlen(line->opt_long) + MIN_WIDTH;
		printf("--%s%*s", line->opt_long, (int)padding, " ");
	}
	printf("%s\n", line->info);
}

static void	printf_header(void)
{
}

static void	printf_footer(void)
{
	printf("\nReport bugs to <lespenel@student.42lyon.fr>.\n");
}
