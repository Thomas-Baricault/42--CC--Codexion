/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/17 10:46:26 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/21 09:24:27 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	monitor_burnouts(t_simulation *simu)
{
	t_coder	*coder;
	int		i;
	int		found;

	i = -1;
	found = 0;
	while (++i < simu->number_of_coders)
	{
		coder = simu->coders[i];
		if (elapsed(simu) - mutint_get(&coder->last_compile)
			>= simu->time_to_burnout)
		{
			mutint_set(&coder->state, ST_BURNOUT);
			log_message(coder, "burned out");
			found = 1;
		}
	}
	return (found);
}

static int	monitor_compiles_end(t_simulation *simu)
{
	int	i;

	i = -1;
	while (++i < simu->number_of_coders)
		if (mutint_get(&simu->coders[i]->compiled)
			< simu->number_of_compiles_required)
			return (0);
	return (1);
}

void	*monitor_start(void *ptr)
{
	t_simulation	*simu;

	simu = ptr;
	simu_wait(simu);
	while (mutint_get(&simu->end) == 0)
	{
		if (monitor_burnouts(simu) || monitor_compiles_end(simu))
		{
			mutint_set(&simu->end, 1);
			break ;
		}
		usleep(1000);
	}
	return (NULL);
}
