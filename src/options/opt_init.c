#include <string.h>

#include "client.h"
#include "options.h"

#define DEFAULT_PORT	33434

void	opt_init(t_options *o)
{
	memset(o, 0, sizeof(t_options));
	o->raw_host = NULL;
	o->max_ttl = 30;
	o->first_ttl = 1;
	o->default_port = DEFAULT_PORT;
	o->numeric = 0;
	o->max_probe = 3;
	o->packet_size = 60;
	o->data_size = o->packet_size - IP_HEADER_LEN - UDP_HEADER_LEN;
}
