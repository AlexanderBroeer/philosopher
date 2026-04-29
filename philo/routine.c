#include "philo.h"

static void	take_forks(t_philo *philo)
{
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		log_state(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		log_state(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		log_state(philo, "has taken a fork");
		pthread_mutex_lock(philo->right_fork);
		log_state(philo, "has taken a fork");
	}
}

static void	eat(t_philo *philo)
{
	take_forks(philo);
	log_state(philo, "is eating");
	pthread_mutex_lock(&philo->meal_mutex);
	philo->last_meal_time = get_time_ms();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->meal_mutex);
	ft_usleep(philo->table->time_to_eat, philo->table);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

static void	*one_philo(t_philo *philo)
{
	pthread_mutex_lock(philo->left_fork);
	log_state(philo, "has taken a fork");
	ft_usleep(philo->table->time_to_die + 10, philo->table);
	pthread_mutex_unlock(philo->left_fork);
	return (NULL);
}

void	*philo_routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->table->num_philos == 1)
		return (one_philo(philo));
	if (philo->id % 2 == 0)
		ft_usleep(philo->table->time_to_eat / 2, philo->table);
	while (!is_stopped(philo->table))
	{
		eat(philo);
		if (is_stopped(philo->table))
			break ;
		log_state(philo, "is sleeping");
		ft_usleep(philo->table->time_to_sleep, philo->table);
		log_state(philo, "is thinking");
	}
	return (NULL);
}
