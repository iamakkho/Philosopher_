/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:27:19 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:38:36 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_BONUS_H
# define PHILO_BONUS_H

# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <unistd.h>
# include <sys/time.h>
# include <sys/wait.h>
# include <pthread.h>
# include <semaphore.h>
# include <signal.h>
# include <fcntl.h>

# define SEM_FORKS		"/philo_forks"
# define SEM_PRINT		"/philo_print"
# define SEM_DEAD		"/philo_dead"
# define SEM_MEALS		"/philo_meals"
# define MAX_PHILOS		200

typedef struct s_data	t_data;

typedef struct s_philo
{
	int			id;
	int			meals_eaten;
	long long	last_meal_time;
	pid_t		pid;
	t_data		*data;
}	t_philo;

struct s_data
{
	int			nb_philos;
	long long	time_to_die;
	long long	time_to_eat;
	long long	time_to_sleep;
	int			must_eat;
	long long	start_time;
	sem_t		*forks;
	sem_t		*print_sem;
	sem_t		*dead_sem;
	sem_t		*meals_sem;
	t_philo		philos[MAX_PHILOS];
	pid_t		pids[MAX_PHILOS];
};

/* utils_bonus.c */
long long	get_time(void);
void		ft_sleep(long long time, t_data *data);
int			ft_atoi(const char *str);

/* init_bonus.c */
int			parse_args(int ac, char **av, t_data *data);
int			init_data(t_data *data);
void		cleanup_sems(t_data *data);

/* actions_bonus.c */
void		print_state(t_philo *philo, char *state);
void		take_forks(t_philo *philo);
void		eat(t_philo *philo);
void		philo_sleep(t_philo *philo);
void		think(t_philo *philo);

/* philo_bonus.c */
void		*monitor_death(void *arg);
void		run_philo(t_philo *philo);
int			start_simulation(t_data *data);

#endif