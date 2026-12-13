/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 16:44:33 by yru               #+#    #+#             */
/*   Updated: 2026/12/13 17:31:19 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	check_coder(t_table *table, t_coder *c, int *all_done)
{
	long	last;
	int		count;

	coder_snapshot(c, &last, &count);
	if (now_ms() - last > table->arg.burnout)
	{
		sim_end(table, c->id);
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