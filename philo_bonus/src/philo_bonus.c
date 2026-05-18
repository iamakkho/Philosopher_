/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:29:54 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:52:43 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	*monitor_death(void *arg)
{
	t_philo		*philo;
	long long	now;

	philo = (t_philo *)arg;
	while (1)
	{
		now = get_time();
		if (now - philo->last_meal_time >= philo->data->time_to_die)
		{
			sem_wait(philo->data->print_sem);
			printf("%lld %d died\n",
				now - philo->data->start_time, philo->id);
			sem_post(philo->data->dead_sem);
			exit(1);
		}
		usleep(500);
	}
	return (NULL);
}

void	run_philo(t_philo *philo)
{
	pthread_t	death_thread;

	philo->last_meal_time = philo->data->start_time;
	if (pthread_create(&death_thread, NULL, monitor_death, philo))
		exit(1);
	pthread_detach(death_thread);
	if (philo->id % 2 == 0)
		usleep(1000);
	while (1)
	{
		take_forks(philo);
		eat(philo);
		if (philo->data->nb_philos == 1)
			break ;
		philo_sleep(philo);
		think(philo);
	}
	exit(0);
}

static void	wait_for_end(t_data *data)
{
	int	i;
	int	status;

	if (data->must_eat != -1)
	{
		i = 0;
		while (i < data->nb_philos)
		{
			sem_wait(data->meals_sem);
			i++;
		}
		i = 0;
		while (i < data->nb_philos)
			kill(data->pids[i++], SIGTERM);
	}
	else
		sem_wait(data->dead_sem);
	i = 0;
	while (i < data->nb_philos)
	{
		waitpid(data->pids[i], &status, 0);
		i++;
	}
}

int	start_simulation(t_data *data)
{
	int		i;
	pid_t	pid;

	data->start_time = get_time();
	i = 0;
	while (i < data->nb_philos)
	{
		pid = fork();
		if (pid < 0)
			return (0);
		if (pid == 0)
			run_philo(&data->philos[i]);
		data->pids[i] = pid;
		i++;
	}
	wait_for_end(data);
	return (1);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac < 5 || ac > 6)
	{
		printf("Usage: ./philo_bonus nb t_die t_eat t_sleep [nb_meals]\n");
		return (1);
	}
	memset(&data, 0, sizeof(t_data));
	if (!parse_args(ac, av, &data))
	{
		printf("Error: invalid arguments\n");
		return (1);
	}
	if (!init_data(&data))
	{
		printf("Error: initialization failed\n");
		return (1);
	}
	start_simulation(&data);
	cleanup_sems(&data);
	return (0);
}
