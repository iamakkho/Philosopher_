/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   actions_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:28:03 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:38:47 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo_bonus.h"

void	print_state(t_philo *philo, char *state)
{
	long long	timestamp;

	sem_wait(philo->data->print_sem);
	timestamp = get_time() - philo->data->start_time;
	printf("%lld %d %s\n", timestamp, philo->id, state);
	sem_post(philo->data->print_sem);
}

void	take_forks(t_philo *philo)
{
	if (philo->data->nb_philos == 1)
	{
		sem_wait(philo->data->forks);
		print_state(philo, "has taken a fork");
		ft_sleep(philo->data->time_to_die + 1, philo->data);
		sem_post(philo->data->forks);
		return ;
	}
	sem_wait(philo->data->forks);
	print_state(philo, "has taken a fork");
	sem_wait(philo->data->forks);
	print_state(philo, "has taken a fork");
}

void	eat(t_philo *philo)
{
	if (philo->data->nb_philos == 1)
		return ;
	print_state(philo, "is eating");
	philo->last_meal_time = get_time();
	philo->meals_eaten++;
	ft_sleep(philo->data->time_to_eat, philo->data);
	sem_post(philo->data->forks);
	sem_post(philo->data->forks);
	if (philo->data->must_eat != -1
		&& philo->meals_eaten >= philo->data->must_eat)
		sem_post(philo->data->meals_sem);
}

void	philo_sleep(t_philo *philo)
{
	print_state(philo, "is sleeping");
	ft_sleep(philo->data->time_to_sleep, philo->data);
}

void	think(t_philo *philo)
{
	print_state(philo, "is thinking");
}
