#include "philo.h"

int	main(int argc, char **argv)
{
	t_table	table;

	if (argc != 5 && argc != 6)
	{
		printf("Usage: ./philo n_philos t_die t_eat t_sleep n_meals\n");
		return (1);
	}
	if (parse_args(argc, argv, &table))
		return (1);
	if (init_table(&table))
		return (1);
	if (run_simulation(&table))
	{
		cleanup_table(&table);
		return (1);
	}
	cleanup_table(&table);
	return (0);
}
