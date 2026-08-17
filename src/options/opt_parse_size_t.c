#include <errno.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "options.h"

int	opt_parse_size_t(char *in, size_t *out, size_t min, size_t max)
{
	char	*endptr;

	errno = 0;
	*out = strtoul(in, &endptr, 0);
	if (errno || *endptr != '\0')
	{
		if (*endptr != '\0')
			fprintf(stderr, "ft_traceroute: invalid value (`%s' near `%s')\n", in, endptr);
		else
			fprintf(stderr, "ft_traceroute: invalid value `%s': %s\n", in, strerror(errno));
		return (PARSE_ERRROR);
	}
	if (max && *out > max)
	{
		fprintf(stderr, "ft_traceroute: option value too big: %s\n", in);
		return (PARSE_ERRROR);
	}
	if (min && *out < min)
	{
		fprintf(stderr, "ft_traceroute: option value too small: %s\n", in);
		return (PARSE_ERRROR);
	}
	return (PARSE_OK);
}
