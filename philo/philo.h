#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef struct s_table	t_table;

typedef struct s_philo
{
	int				id;
	long			meals_eaten;
	long			last_meal_time;
	pthread_mutex_t	meal_mutex;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_t		thread;
	t_table			*table;
}	t_philo;

typedef struct s_table
{
	int				num_philos;
	long			time_to_die;
	long			time_to_eat;
	long			time_to_sleep;
	int				must_eat;
	long			start_time;
	int				stop;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	*forks;
	t_philo			*philos;
}	t_table;

/* parse.c */
int		parse_args(int argc, char **argv, t_table *table);

/* init.c */
int		init_table(t_table *table);

/* time.c */
long	get_time_ms(void);
void	ft_usleep(long ms, t_table *table);

/* log.c */
void	log_state(t_philo *philo, const char *state);

/* routine.c */
void	*philo_routine(void *arg);

/* monitor.c */
void	*monitor_routine(void *arg);

/* simulation.c */
int		run_simulation(t_table *table);

/* utils.c */
int		ft_atoi_safe(const char *s, long *out);
int		is_stopped(t_table *table);
void	set_stopped(t_table *table);

/* cleanup.c */
void	cleanup_table(t_table *table);
int		error_msg(const char *msg);

#endif
