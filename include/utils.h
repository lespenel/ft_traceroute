#ifndef UTILS_H
# define UTILS_H

#include <stddef.h>
#include <stdint.h>
#include <sys/time.h>


uint16_t	uint16_from_raw(const uint8_t *raw);
uint32_t	uint32_from_raw(const uint8_t *raw);
void		print_mem_dump(char *dump_name, const uint8_t *mem, size_t len);

uint64_t	get_time_us(void);
uint64_t	time_elapsed_us(uint64_t start);
void		tv_sub(const struct timeval *a, const struct timeval *b,
				struct timeval *res);

double		ft_sqrt(double x);

int			signal_interrupted(void);
int			signal_setup(void);

#endif
