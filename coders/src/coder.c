/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:20:01 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/19 15:51:50 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	coder_destroy(t_coder **coder)
{
	if (*coder)
	{
		mutint_destroy(&(*coder)->state);
		mutint_destroy(&(*coder)->compiled);
		mutint_destroy(&(*coder)->last_compile);
		free(*coder);
		*coder = NULL;
	}
	return ;
}

int	coder_init(t_coder **coder, int i, t_simulation *simu)
{
	*coder = malloc(sizeof(t_coder));
	if (*coder == NULL)
		return (call_error("malloc"));
	memset(*coder, 0, sizeof(t_coder));
	(*coder)->id = i;
	if (mutint_init(&(*coder)->state) || mutint_init(&(*coder)->compiled)
		|| mutint_init(&(*coder)->last_compile))
		return (coder_destroy(coder), 1);
	(*coder)->simu = simu;
	return (0);
}

void	*coder_start(void *ptr)
{
	t_coder	*coder;

	coder = ptr;
	simu_wait(coder->simu);
	while (coder_compile(coder) && coder_debug(coder) && coder_refactor(coder))
	{
	}
	return (NULL);
}

int	coder_set_state(t_coder *coder, t_state state)
{
	int	res;

	pthread_mutex_lock(&coder->state.lock);
	res = 0;
	if (coder->state.value != ST_BURNOUT && ++res)
		coder->state.value = state;
	pthread_mutex_unlock(&coder->state.lock);
	return (res);
}
