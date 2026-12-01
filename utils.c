/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:53:22 by yru               #+#    #+#             */
/*   Updated: 2026/12/01 17:09:16 by yru              ###   ########.fr       */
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
        exit_error("gettimeofday failed");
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
1) usleep the majority of the time, not CPU intensitve
2) refine last microsec with spinlock
*/
void    precise_usleep(long usec, t_table *table)
{
    long    start;
    long    elapsed;
    long    rem;

    start = gettime(MICROSEC);
    while (gettime(MICROSEC) - start < usec)
    {
        if (simulation_finished(table))
            break;
        elapsed = gettime(MICROSEC) - start;
        rem = usec - elapsed;

        // to get a spinling threshold
        if (rem > 1e3)
            usleep(usec / 2);
        else
        {
            /* spinlock */
            while (gettime(MICROSEC) - start < usec)
                ;
        }
        
    }
}