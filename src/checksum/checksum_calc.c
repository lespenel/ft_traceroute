#include <stddef.h>
#include <stdint.h>

static uint16_t	one_complement_sum(uint16_t	a, uint16_t	b);

uint16_t	checksum_calc(void *data, size_t length)
{
	uint16_t	sum = 0;
	uint16_t	network_order_word = 0;
	uint8_t		*casted_data = data;

	while (length >= 2)
	{
		network_order_word = casted_data[0] << 8 | casted_data[1];
		sum = one_complement_sum(sum, network_order_word);
		casted_data += 2;
		length -= 2;
	}
	if (length == 1)
		sum = one_complement_sum(sum, casted_data[0] << 8);
	return (~sum);
}

static uint16_t	one_complement_sum(uint16_t	a, uint16_t	b)
{
	uint32_t	sum = a + b;
	uint32_t	carry = sum >> 16;

	while (carry)
	{
		sum = (sum & 0xFFFF) + carry;
		carry = sum >> 16;
	}
	return (sum & 0xFFFF);
}
