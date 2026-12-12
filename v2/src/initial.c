/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   initial.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 13:49:53 by yru               #+#    #+#             */
/*   Updated: 2026/12/12 15:30:00 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_single_dongle(t_dongle *d, int cap)
{
	int	stage;

	d->in_use = 0;
	d->able_time = 0;
	d->seq = 0;
	stage = 0;
	if (pthread_mutex_init(&d->mtx, NULL) == 0)
		stage = 1;
	if (stage == 1 && pthread_cond_init(&d->cond, NULL) == 0)
		stage = 2;
	if (stage == 2 && heap_init(&d->queue, cap) == 0) // TODO
		return (0);
	if (stage >= 2)
		pthread_cond_destroy(&d->cond);
	if (stage >= 1)
		pthread_mutex_destroy(&d->mtx);
	return (-1);
}

static int  init_dongles(t_table *t)
{
    int i;

    t->dongles = malloc(sizeof(t_dongle) * t->arg.n_coders);
    if (!t->dongles)
        return (-1);
    i = 0;
    while (i < t->arg.n_coders)
    {
        if (init_single_dongle(&t->dongles[i], t->arg.n_coders))
            return (-1);
        t->dongle_ready++;
        i++;
    }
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
    
    t->coders = malloc(sizeof(t_coder) * t->arg.n_coders);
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
    if (init_dongles(table) != 0 || init_coders(table) != 0)
    {
        destroy_all(table); // TODO
        return (-1);
    }
    return (0);
}