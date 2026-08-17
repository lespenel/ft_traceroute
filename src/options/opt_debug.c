#include <stdio.h>

#include "options.h"

//debug
void opt_print(t_options *o)
{
	printf("ttl          %d\n", o->ttl);
	printf("host		 %s\n", o->hosts);
}
