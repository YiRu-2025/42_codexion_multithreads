/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 16:44:33 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 18:18:25 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_coder(t_table *table, t_coder *c, int *all_done)
{
	long	last;
	int		count;

	pthread_mutex_lock(&c->mtx);
	last = c->last_comp_time;
	count = c->compile_cnt;
	pthread_mutex_unlock(&c->mtx);
	if (gettime_ms() - last >= table->arg.burnout)
	{
		end_simulation(table, c->id);
		return (1);
	}
	if (count < table->arg.required)
		*all_done = 0;
	return (0);
}

static int	scan_coders(t_table *table)
{
	int	i;
	int	all_done;

	i = 0;
	all_done = 1;
	while (i < table->arg.n_coders)
	{
		if (check_coder(table, &table->coders[i], &all_done))
			return (1);
		i++;
	}
	if (all_done)
		end_simulation(table, 0);
	return (all_done);
}

void	*monitor_func(void *data)
{
	t_table	*table;

	table = (t_table *)data;
	while (!scan_coders(table))
		usleep(1000);
	return (NULL);
}