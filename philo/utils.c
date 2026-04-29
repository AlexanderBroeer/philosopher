#include "philo.h"

int	ft_atoi_safe(const char *s, long *out)
{
	long	result;
	int		i;

	result = 0;
	i = 0;
	if (!s || !s[0])
		return (0);
	if (s[0] == '+')
		i++;
	if (!s[i])
		return (0);
	while (s[i])
	{
		if (s[i] < '0' || s[i] > '9')
			return (0);
		result = result * 10 + (s[i] - '0');
		if (result > 2147483647)
			return (0);
		i++;
	}
	*out = result;
	return (1);
}

int	is_stopped(t_table *table)
{
	int	s;

	pthread_mutex_lock(&table->stop_mutex);
	s = table->stop;
	pthread_mutex_unlock(&table->stop_mutex);
	return (s);
}

void	set_stopped(t_table *table)
{
	pthread_mutex_lock(&table->stop_mutex);
	table->stop = 1;
	pthread_mutex_unlock(&table->stop_mutex);
}
