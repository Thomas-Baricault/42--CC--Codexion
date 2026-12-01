/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:09:50 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/17 10:53:06 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	t_simulation	*simu;

	if (argc != 9)
		return (usage_error());
	if (simu_init(&simu, argv + 1) || simu_start(simu))
		return (1);
	simu_destroy(&simu);
	return (0);
}
