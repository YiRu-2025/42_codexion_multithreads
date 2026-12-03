/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 18:10:56 by yru               #+#    #+#             */
/*   Updated: 2026/12/03 18:56:21 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	assign_dongles(t_coder *coder, t_dongle *dongles, int pos)
{
	int	coder_nbr;

	coder_nbr = coder->table->coder_nbr;
	// deadlock problem: circle wait
	coder->left_dongle = &dongles[(pos + 1) % coder_nbr];
	coder->right_dongle = &dongles[pos];
	if (coder->id % 2 == 0)
	{
		coder->left_dongle = &dongles[pos];
		coder->right_dongle = &dongles[(pos + 1) % coder_nbr];
	}
}

static void	coder_init(t_table *table)
{
	int			i;
	t_coder		*coder;

	i = 0;
	while (i++ < table->coder_nbr)
	{
		coder = table->coders + i;
		coder->id = i + 1; // start from 1
		coder->full = false;
		coder->compile_cnt = 0;
		coder->table = table;
		safe_mutex_handle(&coder->coder_mtx, INIT);

		assign_dongles(coder, table->dongles, i);
	}
}

void	data_init(t_table *table)
{
	int	i;

	table->end_simulation = false;
	table->all_threads_ready = false;
	table->threads_running_nbr = 0;
	table->coders = safe_malloc(sizeof(t_coder) * table->coder_nbr);
	safe_mutex_handle(&table->log_mutex, INIT);
	table->dongles = safe_malloc(sizeof(t_dongle) * table->coder_nbr);
	i = 0;
	while (++i < table->coder_nbr)
	{
		safe_mutex_handle(&table->dongles[i].dongle_mtx, INIT);
		table->dongles[i].dongle_id = i;
		table->dongles[i].in_use = false;
		table->dongles[i].able_from = 0;
	}
	coder_init(table);
}
