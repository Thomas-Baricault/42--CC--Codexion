/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:44:41 by tbaricau          #+#    #+#             */
/*   Updated: 2026/02/26 11:23:19 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	simu_parse(t_simulation *simu, char **argv)
{
	int	i;

	i = -1;
	while (++i < 7)
	{
		if (!is_int(argv[i]))
			return (invalid_int_error(argv[i]));
		*((int *)simu + i) = atoi(argv[i]);
	}
	if (strcmp(argv[i], "edf") == 0)
		simu->scheduler = SC_EDF;
	else if (strcmp(argv[i], "fifo") == 0)
		simu->scheduler = SC_FIFO;
	else
		return (invalid_scheduler_error(argv[i]));
	return (0);
}

void	simu_destroy(t_simulation **simu)
{
	int	i;

	if (*simu)
	{
		i = -1;
		while (++i < (*simu)->number_of_coders)
		{
			if ((*simu)->dongles)
				dongle_destroy(&(*simu)->dongles[i]);
			if ((*simu)->coders)
				coder_destroy(&(*simu)->coders[i]);
		}
		free((*simu)->dongles);
		free((*simu)->coders);
		pthread_mutex_destroy(&(*simu)->log_lock);
		pthread_mutex_destroy(&(*simu)->start_lock);
		pthread_cond_destroy(&(*simu)->start_cond);
		mutint_destroy(&(*simu)->end);
		mutint_destroy(&(*simu)->malloc_error);
		free(*simu);
		*simu = NULL;
	}
	return ;
}

int	simu_init(t_simulation **simu, char **argv)
{
	int	i;

	*simu = malloc(sizeof(t_simulation));
	if (*simu == NULL)
		return (call_error("malloc"));
	memset(*simu, 0, sizeof(t_simulation));
	if (simu_parse(*simu, argv))
		return (simu_destroy(simu), 1);
	(*simu)->dongles = malloc(8 * (*simu)->number_of_coders);
	(*simu)->coders = malloc(8 * (*simu)->number_of_coders);
	if ((*simu)->dongles == NULL || (*simu)->coders == NULL)
		return (simu_destroy(simu), call_error("malloc"));
	memset((*simu)->dongles, 0, 8 * (*simu)->number_of_coders);
	memset((*simu)->coders, 0, 8 * (*simu)->number_of_coders);
	i = -1;
	while (++i < (*simu)->number_of_coders)
		if (dongle_init(&(*simu)->dongles[i], *simu)
			|| coder_init(&(*simu)->coders[i], i, *simu))
			return (simu_destroy(simu), 1);
	if (pthread_mutex_init(&(*simu)->log_lock, NULL)
		|| pthread_mutex_init(&(*simu)->start_lock, NULL))
		return (simu_destroy(simu), call_error("pthread_mutex_init"));
	if (pthread_cond_init(&(*simu)->start_cond, NULL))
		return (simu_destroy(simu), call_error("pthread_cond_init"));
	return (mutint_init(&(*simu)->end) || mutint_init(&(*simu)->malloc_error));
}

int	simu_start(t_simulation *simu)
{
	int	i;

	if (pthread_create(&simu->monitor, NULL, monitor_start, simu))
		return (call_error("pthread_create"));
	i = -1;
	while (++i < simu->number_of_coders)
		if (pthread_create(&simu->coders[i]->thread, NULL, coder_start,
				simu->coders[i]))
			return (mutint_set(&simu->end, 1), call_error("pthread_create"));
	simu->starting_time = now();
	pthread_cond_broadcast(&simu->start_cond);
	pthread_join(simu->monitor, NULL);
	i = -1;
	while (++i < simu->number_of_coders)
		pthread_join(simu->coders[i]->thread, NULL);
	if (mutint_get(&simu->malloc_error))
		return (call_error("malloc"));
	return (0);
}

void	simu_wait(t_simulation *simu)
{
	pthread_mutex_lock(&simu->start_lock);
	while (simu->starting_time == 0 && mutint_get(&simu->end) == 0)
		pthread_cond_wait(&simu->start_cond, &simu->start_lock);
	pthread_cond_broadcast(&simu->start_cond);
	pthread_mutex_unlock(&simu->start_lock);
	return ;
}
