/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:18:23 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:35:09 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <pthread.h>

# define MAX_PHILOS 200

typedef struct s_data	t_data;

typedef struct s_philo
{
	int				id;
	int				meals_eaten;
	long long		last_meal_time;
	pthread_t		thread;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	t_data			*data;
}	t_philo;

struct s_data
{
	int				nb_philos;
	long long		time_to_die;
	long long		time_to_eat;
	long long		time_to_sleep;
	int				must_eat;
	int				dead;
	int				all_ate;
	long long		start_time;
	pthread_mutex_t	forks[MAX_PHILOS];
	pthread_mutex_t	print_mutex;
	pthread_mutex_t	state_mutex;
	t_philo			philos[MAX_PHILOS];
};

/* utils.c */
long long	get_time(void);
void		ft_sleep(long long time, t_data *data);
int			ft_atoi(const char *str);
int			is_dead(t_data *data);

/* init.c */
int			parse_args(int ac, char **av, t_data *data);
int			init_data(t_data *data);

/* actions.c */
void		print_state(t_philo *philo, char *state);
void		take_forks(t_philo *philo);
void		eat(t_philo *philo);
void		philo_sleep(t_philo *philo);
void		think(t_philo *philo);

/* monitor.c */
void		check_death(t_data *data);
void		monitor(t_data *data);

/* philo.c */
void		*routine(void *arg);
int			start_simulation(t_data *data);

#endif