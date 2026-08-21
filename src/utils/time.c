#include <bits/types/struct_timeval.h>
#include <stdint.h>
#include <stddef.h>
#include <sys/time.h>

uint64_t	get_time_us(void)
{
	struct timeval	tv;
	uint64_t		elapsed;

	(void)gettimeofday(&tv, NULL);

	elapsed = tv.tv_sec * 1000000ULL;
	elapsed += tv.tv_usec;
	return (elapsed);
}

uint64_t	time_elapsed_us(uint64_t start)
{
	uint64_t	now = get_time_us();

	if (now < start)
		return (0);
	return (now - start);
}

void	tv_sub(const struct timeval *a, const struct timeval *b,
		struct timeval *res)
{
	res->tv_sec = a->tv_sec - b->tv_sec;
	res->tv_usec = a->tv_usec - b->tv_usec;

	if (res->tv_usec < 0)
	{
		res->tv_sec--;
		res->tv_usec += 1000000;
	}
	if (res->tv_sec < 0)
	{
		res->tv_sec = 0;
		res->tv_usec = 0;
	}
}
