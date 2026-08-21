#include <stdint.h>
#include <string.h>

uint32_t	uint32_from_raw(const uint8_t *raw)
{
	uint32_t	ret;

	memcpy(&ret, raw, 4);

	return (ret);
}
