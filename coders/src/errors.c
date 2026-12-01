/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 13:30:22 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/19 12:08:31 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	call_error(char *s)
{
	write(2, "Error: ", 7);
	write(2, s, strlen(s));
	write(2, " failed\n", 8);
	return (1);
}

int	invalid_int_error(char *s)
{
	write(2, "Error: '", 8);
	write(2, s, strlen(s));
	write(2, "' is not a valid positive int\n", 30);
	return (1);
}

int	invalid_scheduler_error(char *s)
{
	write(2, "Error: Invalid scheduler '", 26);
	write(2, s, strlen(s));
	write(2, "'\n", 2);
	return (1);
}

int	usage_error(void)
{
	char	*msg;

	msg = "Usage: ./codexion <number_of_coders> <time_to_burnout>\
 <time_to_compile> <time_to_debug> <time_to_refactor>\
 <number_of_compiles_required> <dongle_cooldown> <scheduler>\n";
	write(2, msg, strlen(msg));
	return (1);
}
