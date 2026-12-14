/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:55:32 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:14:34 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static t_node   make_node(t_coder *c, t_dongle *d)
{
    t_node  node;
    
    node.id = c->id;
    node.seq = d->seq;
    d->seq++;
    if (c->table->arg.strategy == STRATEGY_EDF)
        node.key = c->last_comp_time + c->table->arg.burnout;
    else
        node.key = node.seq;
    return (node);
}

static int dongle_wait(t_coder *c, t_dongle *d)
{
    struct timespec ts;

    while (!sim_stopped(c->table))
    {
        if (!d->in_use && d->queue.data[0].id == c->id)
        {
            if (gettime_ms() >= d->able_time)
                return (1);
            ts.tv_sec = d->able_time / 1000;
            ts.tv_nsec = d->able_time * 1000;
            pthread_cond_timedwait(&d->cond, &d->mtx, &ts);
        }
        else
            pthread_cond_wait(&d->cond, &d->mtx);
    }
    return (0);
}

int dongle_take(t_coder *coder, t_dongle *d)
{
    int granted;

    pthread_mutex_lock(&d->mtx);
    heap_push(&d->queue, make_node(coder, d));
    pthread_cond_broadcast(&d->cond);
    granted = dongle_wait(coder, d);
    if (granted)
    {
        heap_pop(&d->queue);
        d->in_use = 1;
    }
    pthread_mutex_unlock(&d->mtx);
    if (granted)
        log_statue(coder, "has taken a dongle");
    return (granted);
}

void    dongle_release(t_coder *c, t_dongle *d)
{
    pthread_mutex_lock(&d->mtx);
    d->in_use = 0;
    d->able_time = gettime_ms() + c->table->arg.cooldown;
    pthread_cond_broadcast(&d->cond);
    pthread_mutex_unlock(&d->mtx);
}

void    dongle_destroy(t_dongle *d)
{
    pthread_mutex_destroy(&d->mtx);
    pthread_cond_destroy(&d->cond);
    heap_free(&d->queue);
}