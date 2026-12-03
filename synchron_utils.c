/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synchron_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:08:04 by yru               #+#    #+#             */
/*   Updated: 2026/12/03 18:19:16 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
spinlock to synchronize coder start*/
void wait_all_threads(t_table *table)
{
    while(!get_bool(&table->state_mutex, &table->all_threads_ready))
        ;
}

/*
monitor busy waits until all threads are not running
*/
bool     all_threads_running(t_mtx *mtx, long *threads, long coder_nbr)
{
    bool    ret;
    
    ret = false;
    safe_mutex_handle(mtx, LOCK);
    if (*threads == coder_nbr)
        ret = true;
    safe_mutex_handle(mtx, UNLOCK);
    return (ret);
}

/*
increase threads running to synchro with the monitor
*/
void    increase_long(t_mtx *mtx, long *val)
{
    safe_mutex_handle(mtx, LOCK);
    (*val)++;
    safe_mutex_handle(mtx, UNLOCK);
}