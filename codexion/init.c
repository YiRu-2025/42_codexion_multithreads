/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:41:01 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 18:25:09 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	coder_init(t_table *table)
{
	int			i;
	t_coder		*coder;

	i = 0;
	while (i < table->coder_nbr)
	{
		coder = table->coders + i;
		coder->id = i + 1; // start from 1
	
        coder->full = false;
        coder->waiting = true;
        coder->compiling = false;
    
		coder->compile_cnt = 0;
    
		coder->table = table;
		safe_mutex_handle(&coder->coder_mtx, INIT);
		i++;
	}
}

void	data_init(t_table *table)
{
	int	i;

	table->end_simulation = false;
    table->all_coders_full = false;
	
	table->coders = safe_malloc(sizeof(t_coder) * table->coder_nbr);
	table->dongles = safe_malloc(sizeof(t_dongle) * table->coder_nbr);

	safe_mutex_handle(&table->log_mutex, INIT);
	safe_mutex_handle(&table->state_mutex, INIT);
	safe_mutex_handle(&table->scheduler.mutex, INIT);

    safe_cond_handle(&table->start_cond, INIT, NULL, 0);
    safe_cond_handle(&table->ready_cond, INIT, NULL, 0);
    safe_cond_handle(&table->state_cond, INIT, NULL, 0);
    safe_cond_handle(&table->scheduler_cond, INIT, NULL, 0);

	i = 0;
	while (i < table->coder_nbr)
	{
		safe_mutex_handle(&table->dongles[i].dongle_mtx, INIT);
		table->dongles[i].id = i;
		table->dongles[i].in_use = false;
		table->dongles[i].available_at = 0;
		i++;
	}
	coder_init(table);
}
