/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/16 16:23:46 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/21 09:20:59 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_int(char *s)
{
	char	*ptr;

	ptr = s - 1;
	while (*(++ptr))
		if (!('0' <= *ptr && *ptr <= '9'))
			return (0);
	while (*s && *s == '0')
		s++;
	return (strlen(s) < 10 || strcmp(s, "2147483647") <= 0);
}

void	log_message(t_coder *coder, char *s)
{
	pthread_mutex_lock(&coder->simu->log_lock);
	printf("%d %u %s\n", elapsed(coder->simu), (unsigned int)coder->id + 1, s);
	pthread_mutex_unlock(&coder->simu->log_lock);
	return ;
}

long long	now(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	elapsed(t_simulation *simu)
{
	return (now() - simu->starting_time);
}

struct timespec	get_timespec(t_simulation *simu, int elapsed_time)
{
	struct timespec	timespec;

	timespec.tv_sec = (simu->starting_time + elapsed_time) / 1000;
	timespec.tv_nsec = (simu->starting_time + elapsed_time) % 1000 * 1000000;
	return (timespec);
}
