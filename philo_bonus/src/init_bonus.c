/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:29:07 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:38:58 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

static int	is_valid_arg(const char *str)
{
	int	i;

	i = 0;
	if (!str || !str[0])
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

int	parse_args(int ac, char **av, t_data *data)
{
	int	i;

	i = 1;
	while (i < ac)
	{
		if (!is_valid_arg(av[i]))
			return (0);
		i++;
	}
	data->nb_philos = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	data->must_eat = -1;
	if (ac == 6)
		data->must_eat = ft_atoi(av[5]);
	if (data->nb_philos < 1 || data->nb_philos > MAX_PHILOS)
		return (0);
	if (data->time_to_die < 0 || data->time_to_eat < 0)
		return (0);
	if (data->time_to_sleep < 0)
		return (0);
	if (ac == 6 && data->must_eat < 1)
		return (0);
	return (1);
}

static void	unlink_sems(void)
{
	sem_unlink(SEM_FORKS);
	sem_unlink(SEM_PRINT);
	sem_unlink(SEM_DEAD);
	sem_unlink(SEM_MEALS);
}

void	cleanup_sems(t_data *data)
{
	if (data->forks)
		sem_close(data->forks);
	if (data->print_sem)
		sem_close(data->print_sem);
	if (data->dead_sem)
		sem_close(data->dead_sem);
	if (data->meals_sem)
		sem_close(data->meals_sem);
	unlink_sems();
}

int	init_data(t_data *data)
{
	int	i;

	unlink_sems();
	data->forks = sem_open(SEM_FORKS, O_CREAT, 0644, data->nb_philos);
	data->print_sem = sem_open(SEM_PRINT, O_CREAT, 0644, 1);
	data->dead_sem = sem_open(SEM_DEAD, O_CREAT, 0644, 0);
	data->meals_sem = sem_open(SEM_MEALS, O_CREAT, 0644, 0);
	if (data->forks == SEM_FAILED || data->print_sem == SEM_FAILED)
		return (0);
	if (data->dead_sem == SEM_FAILED || data->meals_sem == SEM_FAILED)
		return (0);
	i = 0;
	while (i < data->nb_philos)
	{
		data->philos[i].id = i + 1;
		data->philos[i].meals_eaten = 0;
		data->philos[i].last_meal_time = 0;
		data->philos[i].data = data;
		i++;
	}
	return (1);
}
