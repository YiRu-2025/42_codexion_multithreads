/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:53:22 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 15:46:03 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void    error_exit(const char *msg)
{
    printf("%s\n", msg);
    exit(EXIT_FAILURE);
}

/*
gettimeofday

time_code -> sec, milisec, microsec*/

long    gettime(t_time_code time_code)
{
    struct timeval  tv;

    if (gettimeofday(&tv, NULL))
        error_exit("gettimeofday failed");
    if (time_code == SEC)
        return (tv.tv_sec + (tv.tv_usec / 1e6));
    else if (time_code == MILISEC)
        return ((tv.tv_sec * 1e3) + (tv.tv_usec / 1e3));
    else if (time_code == MICROSEC)
        return ((tv.tv_sec * 1e6) + tv.tv_usec);
    else
        error_exit("wrong input to gettime");
    return (42);
}

/*
precise usleep

why table? is the simulation finished?
1) every time the longest sleeping time is 1ms
2) recalculate rem time after every wakeup
3) check if simulation ends before fall asleep
*/
void    precise_usleep(long usec, t_table *table)
{
    long start;
    long elapsed;
    long remaining;
    long sleep_time;

    start = gettime(MICROSEC);

    while (!simulation_finished(table))
    {
        elapsed = gettime(MICROSEC) - start;

        if (elapsed >= usec)
            break;

        remaining = usec - elapsed;

        /*
         * Sleep in small chunks.
         * This allows the thread to notice simulation termination.
         */
        sleep_time = remaining;
        if (sleep_time > 1000)
            sleep_time = 1000;
        usleep((useconds_t)sleep_time);
    }
}

void    clean(t_table *table)
{
    int i;

    i = 0;
    while (i < table->coder_nbr)
    {
        safe_mutex_handle(
            &table->coders[i].coder_mtx, DESTROY);

        safe_mutex_handle(
            &table->dongles[i].dongle_mtx, DESTROY);

        i++;
    }

    safe_mutex_handle(&table->scheduler.mutex, DESTROY);

    safe_mutex_handle(&table->state_mutex, DESTROY);
    safe_mutex_handle(&table->log_mutex, DESTROY);

    if (pthread_cond_destroy(&table->start_cond) != 0)
        error_exit("start_cond destruction failed");

    if (pthread_cond_destroy(&table->ready_cond) != 0)
        error_exit("ready_cond destruction failed");

    if (pthread_cond_destroy(&table->state_cond) != 0)
        error_exit("state_cond destruction failed");

    free(table->dongles);
    free(table->coders);
}