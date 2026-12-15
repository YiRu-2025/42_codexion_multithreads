/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 17:36:11 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:49:40 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int compiling(t_coder *c, long compile_time)
{
    if (!dongle_take(c, c->fst_dongle))
        return (0);

    if (!dongle_take(c, c->scd_dongle))
    {
        dongle_release(c, c->fst_dongle);
        return (0);
    }
    pthread_mutex_lock(&c->mtx);
    c->last_comp_time = gettime_ms();
    pthread_mutex_unlock(&c->mtx);
    print_phase(c, "is compiling", compile_time);
    if (!sim_stopped(c->table))
    {
        pthread_mutex_lock(&c->mtx);
        c->compile_cnt++;
        pthread_mutex_unlock(&c->mtx);
    }
    dongle_release(c, c->fst_dongle);
    dongle_release(c, c->scd_dongle);
    return (1);
}

void    *coder_func(void *data)
{
    t_coder *c;
    t_args  *arg;
    
    c = (t_coder *)data;
    arg = &c->table->arg;
    if (arg->n_coders == 1)
    {
        dongle_take(c, c->fst_dongle);
        while (!sim_stopped(c->table))
            usleep(200);
        return (NULL);
    }
    while (!sim_stopped(c->table))
    {
        if (!compiling(c, arg->compile))
            break;
        print_phase(c, "is debugging", arg->debug);
        print_phase(c, "is refactoring", arg->refactor);
    }
    return (NULL);
}