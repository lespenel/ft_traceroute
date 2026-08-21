#ifndef CHECKSUM_H
# define CHECKSUM_H

#include <stdint.h>
#include <stddef.h>

uint16_t	checksum_calc(const uint8_t *data, size_t length);
int			checksum_is_valid(const uint8_t *data, size_t len);

#endif
