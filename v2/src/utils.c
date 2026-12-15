/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 16:30:05 by yru               #+#    #+#             */
/*   Updated: 2026/12/14 17:43:02 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int sim_stopped(t_table *table)
{
    int stopped;
    pthread_mutex_lock(&table->log_mtx);
    stopped = table->stop;
    pthread_mutex_unlock(&table->log_mtx);
    return (stopped);
}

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
	while (gettime_ms() < end && !sim_stopped(table))
		usleep(500);
}

void    log_statue(t_coder *coder, char *msg)
{
    t_table *table;
    long    time_stamp;

    table = coder->table;
    time_stamp = gettime_ms() - table->start_time;
    pthread_mutex_lock(&table->log_mtx);
	if (!table->stop)
		printf("%ld %d %s\n", time_stamp, coder->id, msg);
	pthread_mutex_unlock(&table->log_mtx);
}

void    print_phase(t_coder *coder, char *msg, long sleeptime)
{
    log_statue(coder, msg);
    smart_sleep(coder->table, sleeptime);
}

static void wake_all(t_table *table)
{
    int i;

    i = 0;
    while (i < table->arg.n_coders)
    {
        pthread_mutex_lock(&table->dongles[i].mtx);
        pthread_cond_broadcast(&table->dongles[i].cond);    
        pthread_mutex_unlock(&table->dongles[i].mtx);
        i++;
    }
}

void    end_simulation(t_table *table, int id)
{
    long    time_stamp;
    
    pthread_mutex_lock(&table->log_mtx);
    time_stamp = gettime_ms() - table->start_time;
    if (!table->stop && id > 0)
        printf("%ld %d burned out\n", time_stamp, id);
    table->stop = 1;
    pthread_mutex_unlock(&table->log_mtx);
    wake_all(table);
}

void    join_threads(t_table *table)
{
    int i;

    i = 0;
    while (i < table->started)
    {
        pthread_join(table->coders[i].thread, NULL);
        i++;
    }
    if (table->monitor_on)
        pthread_join(table->monitor, NULL);
}

void    clean_all(t_table *table)
{
    int i;

    i = 0;
    while (i < table->dongle_ready)
    {
        dongle_destroy(&table->dongles[i]);
        i++;
    }
    i = 0;
    while (i < table->coder_ready)
    {
        pthread_mutex_destroy(&table->coders[i].mtx);
        i++;
    }
    free(table->dongles);
    free(table->coders);
    pthread_mutex_destroy(&table->log_mtx);
    
}