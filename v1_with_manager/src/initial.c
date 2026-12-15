/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initial.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:49:53 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:14:46 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int init_dongles(t_table *table)
{
	table->dongles = calloc(table->arg.n_coders, sizeof(t_dongle));
	if (!table->dongles)
		return (-1);
	return (0);
}

static int init_manager(t_table *table)
{
	t_manager *manager;

	manager = &table->manager;
	if (pthread_mutex_init(&manager->mtx, NULL) != 0)
		return (-1);
	if (pthread_cond_init(&manager->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&manager->mtx);
		return (-1);
	}
	if (heap_init(&manager->queue, table->arg.n_coders) != 0)
	{
		pthread_cond_destroy(&manager->cond);
		pthread_mutex_destroy(&manager->mtx);
		return (-1);
	}
	manager->next_seq = 0;
	manager->initialized = 1;
	return (0);
}

static void assign_dongles(t_table *t, t_coder *c, int  i)
{
    int l;
    int r;
    
    l = i;
    r = (i + 1) % t->arg.n_coders;
    if (l < r)
    {
        c->fst_dongle = &t->dongles[l];
        c->scd_dongle = &t->dongles[r];
    }
    else
    {
        c->fst_dongle = &t->dongles[r];
        c->scd_dongle = &t->dongles[l];
    }
    return ;
}
static int  init_coders(t_table *t)
{
    int     i;
    t_coder *coder;
    
    t->coders = calloc(t->arg.n_coders, sizeof(t_coder));
    if (!t->coders)
        return (-1);
    i = 0;
    while (i < t->arg.n_coders)
    {
        coder = &t->coders[i];
        coder->id = i + 1;
        coder->compile_cnt = 0;
        coder->last_comp_time = 0;
        coder->table = t;
        assign_dongles(t, coder, i);
            if (pthread_mutex_init(&coder->mtx, NULL) != 0)
            return (-1);
        t->coder_ready++;
        i++;
    }
    return (0);
}
int initial(t_table *table)
{
    if (pthread_mutex_init(&table->log_mtx, NULL) != 0)
        return (-1);
    table->log_ready = 1;
    if (init_dongles(table) != 0 || init_manager(table) != 0
        || init_coders(table) != 0)
        return (-1);
    return (0);
}