#include "philo.h"

static void	setup_philo(t_philo *p, t_table *t, int i)
{
	p->id = i + 1;
	p->meals_eaten = 0;
	p->last_meal_time = 0;
	p->left_fork = &t->forks[i];
	p->right_fork = &t->forks[(i + 1) % t->num_philos];
	p->table = t;
}

static int	init_forks(t_table *table)
{
	int	i;

	table->forks = malloc(sizeof(pthread_mutex_t) * table->num_philos);
	if (!table->forks)
		return (error_msg("malloc failed (forks)"));
	i = 0;
	while (i < table->num_philos)
	{
		pthread_mutex_init(&table->forks[i], NULL);
		i++;
	}
	return (0);
}

static int	init_philos(t_table *table)
{
	int	i;

	table->philos = malloc(sizeof(t_philo) * table->num_philos);
	if (!table->philos)
		return (error_msg("malloc failed (philos)"));
	i = 0;
	while (i < table->num_philos)
	{
		setup_philo(&table->philos[i], table, i);
		pthread_mutex_init(&table->philos[i].meal_mutex, NULL);
		i++;
	}
	return (0);
}

int	init_table(t_table *table)
{
	table->start_time = 0;
	table->stop = 0;
	table->forks = NULL;
	table->philos = NULL;
	pthread_mutex_init(&table->stop_mutex, NULL);
	pthread_mutex_init(&table->print_mutex, NULL);
	if (init_forks(table) || init_philos(table))
	{
		cleanup_table(table);
		return (1);
	}
	return (0);
}
