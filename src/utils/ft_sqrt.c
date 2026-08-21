double	ft_sqrt(double x)
{
	double	r;
	double	next;
	double	diff;

	if (x <= 0.0)
		return (0.0);

	r = x;
	while (1)
	{
		next = (r + x / r) / 2.0;

		diff = next - r;
		if (diff < 0.0)
			diff = -diff;

		if (diff < 0.0005)
			return (next);

		r = next;
	}
}
