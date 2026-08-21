#include <stdint.h>
#include <string.h>

uint16_t	uint16_from_raw(const uint8_t *raw)
{
	uint16_t	ret;

	memcpy(&ret, raw, 2);

	return (ret);
}
