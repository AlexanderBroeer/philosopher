#include "philo.h"

static int	create_philos(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		table->philos[i].last_meal_time = table->start_time;
		if (pthread_create(&table->philos[i].thread, NULL,
				philo_routine, &table->philos[i]) != 0)
		{
			set_stopped(table);
			while (--i >= 0)
				pthread_join(table->philos[i].thread, NULL);
			return (error_msg("pthread_create failed"));
		}
		i++;
	}
	return (0);
}

static void	join_philos(t_table *table)
{
	int	i;

	i = 0;
	while (i < table->num_philos)
	{
		pthread_join(table->philos[i].thread, NULL);
		i++;
	}
}

int	run_simulation(t_table *table)
{
	pthread_t	monitor;

	if (table->must_eat == 0)
		return (0);
	table->start_time = get_time_ms();
	if (create_philos(table))
		return (1);
	if (pthread_create(&monitor, NULL, monitor_routine, table) != 0)
	{
		set_stopped(table);
		join_philos(table);
		return (error_msg("pthread_create failed (monitor)"));
	}
	pthread_join(monitor, NULL);
	join_philos(table);
	return (0);
}
