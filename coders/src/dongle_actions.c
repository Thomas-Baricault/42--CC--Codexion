/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_actions.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 15:37:40 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/19 15:51:17 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	dongle_add_waiter(t_dongle *dongle, t_coder *coder)
{
	t_waiter	**ptr;
	t_waiter	*waiter;

	waiter = malloc(sizeof(t_waiter));
	if (waiter == NULL)
		return (1);
	waiter->coder = coder;
	waiter->deadline = mutint_get(&coder->last_compile)
		+ dongle->simu->time_to_burnout;
	waiter->next = NULL;
	ptr = &dongle->waiters;
	while (*ptr && (dongle->simu->scheduler == SC_FIFO
			|| (*ptr)->deadline < waiter->deadline))
		ptr = &(*ptr)->next;
	if (*ptr)
		waiter->next = (*ptr)->next;
	*ptr = waiter;
	return (0);
}

static int	dongle_try_take(t_dongle *dongle, t_coder *coder)
{
	t_waiter	*waiter;
	int			t;

	t = elapsed(dongle->simu);
	if (!dongle->taken && t >= dongle->available_time
		&& dongle->waiters->coder == coder)
	{
		waiter = dongle->waiters;
		dongle->waiters = waiter->next;
		free(waiter);
		dongle->taken = 1;
		return (1);
	}
	return (0);
}

int	dongle_take(t_dongle *dongle, t_coder *coder)
{
	struct timespec	timespec;

	pthread_mutex_lock(&dongle->lock);
	if (dongle_add_waiter(dongle, coder))
		return (mutint_set(&dongle->simu->end, 1),
			mutint_set(&dongle->simu->malloc_error, 1), 1);
	while (!mutint_get(&dongle->simu->end))
	{
		if (mutint_get(&coder->state) == ST_BURNOUT)
			return (1);
		if (dongle_try_take(dongle, coder))
			return (pthread_mutex_unlock(&dongle->lock), 0);
		timespec = get_timespec(dongle->simu, elapsed(dongle->simu));
		pthread_cond_timedwait(&dongle->cond, &dongle->lock, &timespec);
	}
	pthread_mutex_unlock(&dongle->lock);
	return (1);
}

void	dongle_release(t_dongle *dongle)
{
	pthread_mutex_unlock(&dongle->lock);
	dongle->taken = 0;
	dongle->available_time = elapsed(dongle->simu)
		+ dongle->simu->dongle_cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->lock);
	return ;
}
