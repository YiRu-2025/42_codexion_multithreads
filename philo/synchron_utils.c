/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synchron_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:08:04 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 15:09:30 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
condition variable to synchronize coder start*/
void    wait_all_threads(t_table *table)
{
    safe_mutex_handle(&table->state_mutex, LOCK);

    table->threads_running_nbr++;

    if (table->threads_running_nbr == table->coder_nbr)
        pthread_cond_signal(&table->ready_cond);

    while (!table->all_threads_ready && !table->end_simulation)
        pthread_cond_wait(&table->start_cond, &table->state_mutex);

    safe_mutex_handle(&table->state_mutex, UNLOCK);
}
