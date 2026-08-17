#include <string.h>
#include <unistd.h>

#include "options.h"

void	opt_init(t_options *o)
{
	memset(o, 0, sizeof(t_options));
	o->ttl = -1;
}
