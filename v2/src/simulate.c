/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:54:10 by yru               #+#    #+#             */
/*   Updated: 2026/12/12 17:40:04 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int  coder_threads(t_table *t)
{
    int     i;
    t_coder *coder;
    i = 0;
    while (i < t->arg.n_coders)
    {
        coder = &t->coders[i];
        coder->last_comp_time = t->start_time;
        if (pthread_create(&coder->thread, NULL, coder_func, coder) != 0)
            return (-1);
        t->started++;
        i++;
    }
    return (0);
}

static int  monitor_thread(t_table *t)
{
    if (pthread_create(&t->monitor, NULL, monitor_func, t) != 0)
        return (-1);
    else
    {
        t->monitor_on = 1;
        return (0);
    }
}

int simulation(t_table *table)
{
    int     i;
    t_coder *coder;
    table->start_time = gettime_ms();
    if (coder_threads(table) != 0 || monitor_thread(table) != 0)
    {
        end_simulation(table, 0);
        return (-1);
    }
    return (0);
}