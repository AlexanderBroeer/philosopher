#include "philo.h"

void	log_state(t_philo *philo, const char *state)
{
	long	ts;

	pthread_mutex_lock(&philo->table->print_mutex);
	if (is_stopped(philo->table))
	{
		pthread_mutex_unlock(&philo->table->print_mutex);
		return ;
	}
	ts = get_time_ms() - philo->table->start_time;
	printf("%ld %d %s\n", ts, philo->id, state);
	pthread_mutex_unlock(&philo->table->print_mutex);
}
