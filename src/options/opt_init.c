#include <string.h>

#include "options.h"

void	opt_init(t_options *o)
{
	memset(o, 0, sizeof(t_options));
	o->raw_host = NULL;
	o->max_ttl = 30;
	o->first_ttl = 1;
}
