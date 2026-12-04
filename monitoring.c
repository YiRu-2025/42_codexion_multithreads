/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitoring.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:10:10 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 15:16:41 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void    get_deadline(struct timespec *ts)
{
    clock_gettime(CLOCK_REALTIME, ts);

    ts->tv_nsec += 1000000L;

    if (ts->tv_nsec >= 1000000000L)
    {
        ts->tv_sec++;
        ts->tv_nsec -= 1000000000L;
    }
}

static bool coder_burnout(t_coder *coder)
{
    long    elapsed;
    long    t_to_burnout;

    if (get_bool(&coder->coder_mtx, &coder->full))
        return (false);
    elapsed = gettime(MILISEC) - get_long(&coder->coder_mtx, &coder->last_compile_time);
    // convert back to millisec
    t_to_burnout = coder->table->time_to_burnout / 1e3;
    return (elapsed >= t_to_burnout);
}

void    *monitor_func(void *data)
{
    t_table         *table;
    struct timespec deadline;
    int             i;

    table = (t_table *)data;

    safe_mutex_handle(&table->state_mutex, LOCK);

    while (table->threads_running_nbr < table->coder_nbr
        && !table->end_simulation)
    {
        pthread_cond_wait(&table->ready_cond, &table->state_mutex);
    }

    safe_mutex_handle(&table->state_mutex, UNLOCK);

    while (!simulation_finished(table))
    {
        i = 0;
        while (i < table->coder_nbr && !simulation_finished(table))
        {
            if (coder_burnout(&table->coders[i]))
            {
                write_status(BURNOUT, &table->coders[i], DEBUG_MODE);
                return (NULL);
            }
            i++;
        }

        safe_mutex_handle(&table->state_mutex, LOCK);

        if (!table->end_simulation)
        {
            get_deadline(&deadline);
            pthread_cond_timedwait(
                &table->state_cond,
                &table->state_mutex,
                &deadline);
        }

        safe_mutex_handle(&table->state_mutex, UNLOCK);
    }

    return (NULL);
}