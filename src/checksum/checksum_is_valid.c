#include "checksum.h"

int	checksum_is_valid(const uint8_t *data, size_t len)
{
	uint16_t	checksum = checksum_calc(data, len);

	if (checksum != 0)
		return (-1);

	return (0);
}
