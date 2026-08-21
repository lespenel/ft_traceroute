#include <stdint.h>
#include <stdio.h>

void	print_mem_dump(char *dump_name, const uint8_t *mem, size_t len)
{
	if (dump_name != NULL)
		printf("%s\n", dump_name);
	printf(" ");
	for (size_t i = 0; i < len; ++i)
	{
		printf("%02x", mem[i]);
		if (i % 2 && i < len)
			printf(" ");
	}
	printf("\n");
}
