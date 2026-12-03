/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:10:10 by yru               #+#    #+#             */
/*   Updated: 2026/12/03 18:41:11 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static bool coder_burnout(t_coder *coder)
{
    long    elapsed;
    long t_to_burnout;

    if (get_bool(&coder->coder_mtx, &coder->full))
        return (false);
    elapsed = gettime(MILISEC) - get_long(&coder->coder_mtx, &coder->last_compile_time);
    // convert back to millisec
    t_to_burnout = coder->table->time_to_burnout / 1e3;
    if (elapsed > t_to_burnout)
        return (true);
    return (false);
}


void    *monitor_func(void *data)
{
    t_table *table;
    int     i;
    
    table = (t_table *)data;
    
    // make sure all coders running
    // spinlock until all threads run
    while (!all_threads_running(&table->log_mutex, &table->threads_running_nbr, table->coder_nbr))
        ;
    
    // constantly check time to burnout
    while (!simulation_finished(table))
    {
        i = 0;
        while (i++ < table->coder_nbr && !simulation_finished(table))
        {
            if (coder_burnout(table->coders + i))
            {
                set_bool(&table->log_mutex, &table->end_simulation, true);
                write_status(BURNOUT, table->coders + i, DEBUG_MODE);
            }
        }
    }
    return (NULL);
}