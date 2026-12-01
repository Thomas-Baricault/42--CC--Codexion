/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: tbaricau <tbaricau@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/19 15:55:49 by tbaricau          #+#    #+#             */
/*   Updated: 2026/01/21 09:24:39 by tbaricau         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>

typedef enum e_scheduler
{
	SC_EDF,
	SC_FIFO,
}	t_scheduler;

typedef enum e_state
{
	ST_NONE,
	ST_BURNOUT,
	ST_COMPILE,
	ST_DEBUG,
	ST_REFACTOR,
}	t_state;

typedef struct s_mutint
{
	pthread_mutex_t	lock;
	int				value;
}	t_mutint;

typedef struct s_simulation	t_simulation;

typedef struct s_coder
{
	pthread_t		thread;
	int				id;
	t_mutint		state;
	t_mutint		compiled;
	t_mutint		last_compile;
	t_simulation	*simu;
}	t_coder;

typedef struct s_waiter
{
	t_coder			*coder;
	int				deadline;
	struct s_waiter	*next;
}	t_waiter;

typedef struct s_dongle
{
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				taken;
	int				available_time;
	t_waiter		*waiters;
	t_simulation	*simu;
}	t_dongle;

typedef struct s_simulation
{
	int				number_of_coders;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				number_of_compiles_required;
	int				dongle_cooldown;
	t_scheduler		scheduler;
	t_dongle		**dongles;
	t_coder			**coders;
	pthread_mutex_t	log_lock;
	pthread_mutex_t	start_lock;
	pthread_cond_t	start_cond;
	t_mutint		end;
	long long		starting_time;
	pthread_t		monitor;
	t_mutint		malloc_error;
}	t_simulation;

void			coder_destroy(t_coder **coder);
int				coder_init(t_coder **coder, int i, t_simulation *simu);
void			*coder_start(void *ptr);
int				coder_set_state(t_coder *coder, t_state state);

int				coder_compile(t_coder *coder);
int				coder_debug(t_coder *coder);
int				coder_refactor(t_coder *coder);

void			dongle_destroy(t_dongle **dongle);
int				dongle_init(t_dongle **dongle, t_simulation *simu);

int				dongle_take(t_dongle *dongle, t_coder *coder);
void			dongle_release(t_dongle *dongle);

int				call_error(char *s);
int				invalid_int_error(char *s);
int				invalid_scheduler_error(char *s);
int				usage_error(void);

void			mutint_destroy(t_mutint *mutint);
int				mutint_init(t_mutint *mutint);
int				mutint_get(t_mutint *mutint);
void			mutint_set(t_mutint *mutint, int value);
void			mutint_add(t_mutint *mutint, int delta);

void			simu_destroy(t_simulation **simu);
int				simu_init(t_simulation **simu, char **argv);
int				simu_start(t_simulation *simu);
void			simu_wait(t_simulation *simu);

void			*monitor_start(void *ptr);

int				is_int(char *s);
void			log_message(t_coder *coder, char *s);
long long		now(void);
int				elapsed(t_simulation *simu);
struct timespec	get_timespec(t_simulation *simu, int elapsed_time);

#endif
