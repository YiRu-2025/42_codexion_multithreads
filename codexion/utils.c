/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 17:32:36 by yru               #+#    #+#             */
/*   Updated: 2026/12/05 17:57:28 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"


void    error_exit(const char *msg)
{
    fprintf(stderr, "%s\n", msg);
    exit(EXIT_FAILURE);
}

// time func
#include "codexion.h"

t_time_us    get_time(void)
{
    struct timespec ts;

    if (clock_gettime(CLOCK_MONOTONIC, &ts) != 0)
        error_exit("clock_gettime failed");
    return ((t_time_us)ts.tv_sec * 1000000
        + (t_time_us)ts.tv_nsec / 1000);
}

void    sleeping(t_time_us duration)
{
    t_time_us   start;

    start = get_time();
    while (get_time() - start < duration)
    {
        if (duration - (get_time() - start) > 1000)
            usleep(1000);
        else
            usleep(100);
    }
}