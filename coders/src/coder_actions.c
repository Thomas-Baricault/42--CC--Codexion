/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_actions.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:38:28 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/19 15:55:40 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	coder_sleep(t_coder *coder, int ms)
{
	int	t;

	t = elapsed(coder->simu) + ms;
	while (elapsed(coder->simu) < t && !mutint_get(&coder->simu->end)
		&& mutint_get(&coder->state) != ST_BURNOUT)
		usleep(1000);
	return ;
}

static void	coder_resolve_dongles(t_coder *coder, t_dongle **dongles)
{
	t_dongle	*tmp;

	dongles[0] = coder->simu->dongles[coder->id];
	dongles[1] = coder->simu->dongles[(coder->id + 1)
		% coder->simu->number_of_coders];
	if (coder->id % 2)
	{
		tmp = dongles[0];
		dongles[0] = dongles[1];
		dongles[1] = tmp;
	}
	return ;
}

int	coder_compile(t_coder *coder)
{
	t_dongle	*dongles[2];

	if (!mutint_get(&coder->simu->end) && coder_set_state(coder, ST_COMPILE))
	{
		coder_resolve_dongles(coder, dongles);
		if (dongle_take(dongles[0], coder))
			return (0);
		log_message(coder, "has taken a dongle");
		if (dongle_take(dongles[1], coder))
			return (0);
		log_message(coder, "has taken a dongle");
		mutint_set(&coder->last_compile, elapsed(coder->simu));
		log_message(coder, "is compiling");
		coder_sleep(coder, coder->simu->time_to_compile);
		dongle_release(dongles[0]);
		dongle_release(dongles[1]);
		mutint_add(&coder->compiled, 1);
		return (1);
	}
	return (0);
}

int	coder_debug(t_coder *coder)
{
	if (!mutint_get(&coder->simu->end) && coder_set_state(coder, ST_DEBUG))
	{
		log_message(coder, "is debugging");
		coder_sleep(coder, coder->simu->time_to_debug);
		return (1);
	}
	return (0);
}

int	coder_refactor(t_coder *coder)
{
	if (!mutint_get(&coder->simu->end) && coder_set_state(coder, ST_REFACTOR))
	{
		log_message(coder, "is refactoring");
		coder_sleep(coder, coder->simu->time_to_refactor);
		return (1);
	}
	return (0);
}
