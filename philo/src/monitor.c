/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:20:38 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:36:42 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static void	check_meals(t_data *data)
{
	int	i;
	int	all_done;

	if (data->must_eat == -1)
		return ;
	all_done = 1;
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->state_mutex);
		if (data->philos[i].meals_eaten < data->must_eat)
			all_done = 0;
		pthread_mutex_unlock(&data->state_mutex);
		i++;
	}
	if (all_done)
	{
		pthread_mutex_lock(&data->state_mutex);
		data->dead = 1;
		data->all_ate = 1;
		pthread_mutex_unlock(&data->state_mutex);
	}
}

void	check_death(t_data *data)
{
	int			i;
	long long	last_meal;
	long long	now;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_lock(&data->state_mutex);
		last_meal = data->philos[i].last_meal_time;
		pthread_mutex_unlock(&data->state_mutex);
		now = get_time();
		if (now - last_meal >= data->time_to_die)
		{
			pthread_mutex_lock(&data->state_mutex);
			data->dead = 1;
			pthread_mutex_unlock(&data->state_mutex);
			pthread_mutex_lock(&data->print_mutex);
			printf("%lld %d died\n",
				now - data->start_time, data->philos[i].id);
			pthread_mutex_unlock(&data->print_mutex);
			return ;
		}
		i++;
	}
}

void	monitor(t_data *data)
{
	while (1)
	{
		check_death(data);
		check_meals(data);
		if (is_dead(data))
			return ;
		usleep(500);
	}
}
