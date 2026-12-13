/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 17:55:32 by yru               #+#    #+#             */
/*   Updated: 2026/12/13 18:24:30 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int dongle_take(t_coder *coder, t_dongle *d)
{
    int granted;

    pthread_mutex_lock(&d->mtx);
    heap_push(&d->queue, make_node(coder, d));
    pthread_cond_broadcast(&d->cond);
    granted = dongle_wait(coder, d);
    if (granted)
    {
        heap_pop(&d->queue);
        d->in_use = 1;
    }
    pthread_mutex_unlock(&d->mtx);
    if (granted)
        log_state(coder, "has taken a dongle");
    return (granted);
}