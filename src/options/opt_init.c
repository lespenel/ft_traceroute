#include <string.h>

#include "options.h"

void	opt_init(t_options *o)
{
	memset(o, 0, sizeof(t_options));
	o->host = NULL;
	o->ttl = -1;
}
