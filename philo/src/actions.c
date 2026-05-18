/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:19:18 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:35:22 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	print_state(t_philo *philo, char *state)
{
	long long	timestamp;

	pthread_mutex_lock(&philo->data->print_mutex);
	if (!is_dead(philo->data))
	{
		timestamp = get_time() - philo->data->start_time;
		printf("%lld %d %s\n", timestamp, philo->id, state);
	}
	pthread_mutex_unlock(&philo->data->print_mutex);
}

void	take_forks(t_philo *philo)
{
	if (philo->data->nb_philos == 1)
	{
		pthread_mutex_lock(philo->left_fork);
		print_state(philo, "has taken a fork");
		ft_sleep(philo->data->time_to_die + 1, philo->data);
		pthread_mutex_unlock(philo->left_fork);
		return ;
	}
	if (philo->id % 2 == 0)
	{
		pthread_mutex_lock(philo->right_fork);
		print_state(philo, "has taken a fork");
		pthread_mutex_lock(philo->left_fork);
		print_state(philo, "has taken a fork");
	}
	else
	{
		pthread_mutex_lock(philo->left_fork);
		print_state(philo, "has taken a fork");
		usleep(500);
		pthread_mutex_lock(philo->right_fork);
		print_state(philo, "has taken a fork");
	}
}

void	eat(t_philo *philo)
{
	if (philo->data->nb_philos == 1)
		return ;
	print_state(philo, "is eating");
	pthread_mutex_lock(&philo->data->state_mutex);
	philo->last_meal_time = get_time();
	philo->meals_eaten++;
	pthread_mutex_unlock(&philo->data->state_mutex);
	ft_sleep(philo->data->time_to_eat, philo->data);
	pthread_mutex_unlock(philo->left_fork);
	pthread_mutex_unlock(philo->right_fork);
}

void	philo_sleep(t_philo *philo)
{
	print_state(philo, "is sleeping");
	ft_sleep(philo->data->time_to_sleep, philo->data);
}

void	think(t_philo *philo)
{
	long long	think_time;

	print_state(philo, "is thinking");
	think_time = philo->data->time_to_die
		- philo->data->time_to_eat
		- philo->data->time_to_sleep;
	if (think_time < 0)
		think_time = 0;
	think_time /= 2;
	if (think_time > 0)
		ft_sleep(think_time, philo->data);
}
