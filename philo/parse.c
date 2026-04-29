#include "philo.h"

static int	parse_pos(const char *s, long *out, long min, const char *name)
{
	if (!ft_atoi_safe(s, out) || *out < min)
	{
		printf("Error: invalid %s\n", name);
		return (1);
	}
	return (0);
}

int	parse_args(int argc, char **argv, t_table *table)
{
	long	n_philos;
	long	n_meals;

	if (parse_pos(argv[1], &n_philos, 1, "number_of_philosophers"))
		return (1);
	if (n_philos > 200)
		return (error_msg("too many philosophers (max 200)"));
	table->num_philos = (int)n_philos;
	if (parse_pos(argv[2], &table->time_to_die, 1, "time_to_die"))
		return (1);
	if (parse_pos(argv[3], &table->time_to_eat, 1, "time_to_eat"))
		return (1);
	if (parse_pos(argv[4], &table->time_to_sleep, 1, "time_to_sleep"))
		return (1);
	table->must_eat = -1;
	if (argc == 6)
	{
		if (parse_pos(argv[5], &n_meals, 0, "n_meals"))
			return (1);
		table->must_eat = (int)n_meals;
	}
	return (0);
}
