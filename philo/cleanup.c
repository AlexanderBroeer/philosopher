#include "philo.h"

int	error_msg(const char *msg)
{
	printf("Error: %s\n", msg);
	return (1);
}

void	cleanup_table(t_table *table)
{
	int	i;

	if (table->philos)
	{
		i = 0;
		while (i < table->num_philos)
		{
			pthread_mutex_destroy(&table->philos[i].meal_mutex);
			i++;
		}
		free(table->philos);
	}
	if (table->forks)
	{
		i = 0;
		while (i < table->num_philos)
		{
			pthread_mutex_destroy(&table->forks[i]);
			i++;
		}
		free(table->forks);
	}
	pthread_mutex_destroy(&table->print_mutex);
	pthread_mutex_destroy(&table->stop_mutex);
}
