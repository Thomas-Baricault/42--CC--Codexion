/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:44:11 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/21 09:37:23 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	dongle_destroy(t_dongle **dongle)
{
	t_waiter	*waiter;

	if (*dongle)
	{
		pthread_mutex_destroy(&(*dongle)->lock);
		pthread_cond_destroy(&(*dongle)->cond);
		while ((*dongle)->waiters)
		{
			waiter = (*dongle)->waiters;
			(*dongle)->waiters = waiter->next;
			free(waiter);
		}
		free(*dongle);
		*dongle = NULL;
	}
	return ;
}

int	dongle_init(t_dongle **dongle, t_simulation *simu)
{
	*dongle = malloc(sizeof(t_dongle));
	if (*dongle == NULL)
		return (call_error("malloc"));
	memset(*dongle, 0, sizeof(t_dongle));
	if (pthread_mutex_init(&(*dongle)->lock, NULL))
		return (dongle_destroy(dongle), call_error("pthread_mutex_init"));
	if (pthread_cond_init(&(*dongle)->cond, NULL))
		return (dongle_destroy(dongle), call_error("pthread_cond_init"));
	(*dongle)->simu = simu;
	return (0);
}
