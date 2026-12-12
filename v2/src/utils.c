/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:30:05 by yru               #+#    #+#             */
/*   Updated: 2026/12/12 18:29:10 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long    gettime_ms(void)
{
    struct  timeval tv;
    
    gettimeofday(&tv, NULL);
    return (tv.tv_sec * 1000L + tv.tv_usec / 1000L);
}

void	smart_sleep(t_table *table, long ms)
{
	long	end;

	end = gettime_ms() + ms;
	while (gettime_ms() < end && !simulation_stopped(table))
		usleep(500);
}

void    phase(t_coder *c, char *msg, long sleeptime)
{
    t_table *table;
    long    time_stamp;

    table = &c->table;
    time_stamp = gettime_ms() - table->start_time;
    pthread_mutex_lock(&table->log_mtx);
	if (!table->stop)
		printf("%ld %d %s\n", time_stamp, c->id, msg);
	pthread_mutex_unlock(&table->log_mtx);
    smart_sleep(&table, sleeptime);
}