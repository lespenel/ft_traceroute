#include <stdint.h>
#include <stdio.h>

/**
 * @note Must be in host byte order.
 */
void	iptoa(uint32_t ip, char *out)
{
	int	a = (ip >> 24) & 0xFF;
	int	b = (ip >> 16) & 0xFF;
	int	c = (ip >> 8) & 0xFF;
	int	d = ip & 0xFF;

	sprintf(out, "%u.%u.%u.%u", a, b ,c, d);
}
