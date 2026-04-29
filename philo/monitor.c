#include "philo.h"

static void	announce_death(t_philo *philo)
{
	long	ts;

	pthread_mutex_lock(&philo->table->print_mutex);
	set_stopped(philo->table);
	ts = get_time_ms() - philo->table->start_time;
	printf("%ld %d died\n", ts, philo->id);
	pthread_mutex_unlock(&philo->table->print_mutex);
}

static int	check_death(t_philo *philo)
{
	long	elapsed;

	pthread_mutex_lock(&philo->meal_mutex);
	elapsed = get_time_ms() - philo->last_meal_time;
	pthread_mutex_unlock(&philo->meal_mutex);
	if (elapsed > philo->table->time_to_die)
	{
		announce_death(philo);
		return (1);
	}
	return (0);
}

static int	all_ate_enough(t_table *table)
{
	int	i;
	int	done;

	if (table->must_eat == -1)
		return (0);
	done = 0;
	i = 0;
	while (i < table->num_philos)
	{
		pthread_mutex_lock(&table->philos[i].meal_mutex);
		if (table->philos[i].meals_eaten >= table->must_eat)
			done++;
		pthread_mutex_unlock(&table->philos[i].meal_mutex);
		i++;
	}
	return (done == table->num_philos);
}

void	*monitor_routine(void *arg)
{
	t_table	*table;
	int		i;

	table = (t_table *)arg;
	while (!is_stopped(table))
	{
		i = 0;
		while (i < table->num_philos)
		{
			if (check_death(&table->philos[i]))
				return (NULL);
			i++;
		}
		if (all_ate_enough(table))
		{
			set_stopped(table);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
