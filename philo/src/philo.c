/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtodzzi <mtodzzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/05/18 20:21:05 by mtodzzi           #+#    #+#             */
/*   Updated: 2026/05/18 20:36:50 by mtodzzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*routine(void *arg)
{
	t_philo	*philo;

	philo = (t_philo *)arg;
	if (philo->id % 2 == 0)
		usleep(15000);
	while (!is_dead(philo->data))
	{
		take_forks(philo);
		eat(philo);
		if (philo->data->nb_philos == 1)
			break ;
		philo_sleep(philo);
		think(philo);
	}
	return (NULL);
}

int	start_simulation(t_data *data)
{
	int	i;

	data->start_time = get_time();
	i = 0;
	while (i < data->nb_philos)
	{
		data->philos[i].last_meal_time = data->start_time;
		i++;
	}
	i = 0;
	while (i < data->nb_philos)
	{
		if (pthread_create(&data->philos[i].thread, NULL,
				routine, &data->philos[i]))
			return (0);
		i++;
	}
	monitor(data);
	i = 0;
	while (i < data->nb_philos)
	{
		pthread_join(data->philos[i].thread, NULL);
		i++;
	}
	return (1);
}

static void	cleanup(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_philos)
	{
		pthread_mutex_destroy(&data->forks[i]);
		i++;
	}
	pthread_mutex_destroy(&data->print_mutex);
	pthread_mutex_destroy(&data->state_mutex);
}

int	main(int ac, char **av)
{
	t_data	data;

	if (ac < 5 || ac > 6)
	{
		printf("Usage: ./philo nb_philos t_die t_eat t_sleep [nb_meals]\n");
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
	cleanup(&data);
	return (0);
}
