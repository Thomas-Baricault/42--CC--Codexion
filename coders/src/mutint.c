/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mutint.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 21:59:44 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/19 12:49:52 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	mutint_destroy(t_mutint *mutint)
{
	pthread_mutex_destroy(&mutint->lock);
	return ;
}

int	mutint_init(t_mutint *mutint)
{
	if (pthread_mutex_init(&mutint->lock, NULL))
		return (call_error("pthread_mutex_init"));
	mutint->value = 0;
	return (0);
}

int	mutint_get(t_mutint *mutint)
{
	int	res;

	pthread_mutex_lock(&mutint->lock);
	res = mutint->value;
	pthread_mutex_unlock(&mutint->lock);
	return (res);
}

void	mutint_set(t_mutint *mutint, int value)
{
	pthread_mutex_lock(&mutint->lock);
	mutint->value = value;
	pthread_mutex_unlock(&mutint->lock);
	return ;
}

void	mutint_add(t_mutint *mutint, int delta)
{
	pthread_mutex_lock(&mutint->lock);
	mutint->value += delta;
	pthread_mutex_unlock(&mutint->lock);
	return ;
}
