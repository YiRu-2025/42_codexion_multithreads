/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/06 17:59:58 by yru               #+#    #+#             */
/*   Updated: 2026/12/06 18:00:33 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */


#include "codexion.h"

/*
** These functions require the caller to hold dongle->dongle_mtx.
*/

bool    dongle_available_locked(t_dongle *dongle)
{
    if (dongle->in_use)
        return (false);
    if (get_time() < dongle->available_at)
        return (false);
    return (true);
}

void    dongle_assign_locked(t_dongle *dongle, t_coder *coder)
{
    dongle->in_use = true;
    dongle->owner_id = coder->id;
}

bool    dongle_release(t_dongle *dongle, t_coder *coder)
{
    bool    released;
    t_time_us release_time;

    released = false;
    safe_mutex_handle(&dongle->dongle_mtx, LOCK);
    if (dongle->in_use && dongle->owner_id == coder->id)
    {
        release_time = get_time();
        dongle->in_use = false;
        dongle->owner_id = -1;
        dongle->available_at =
            release_time + coder->table->dongle_cooldown;
        released = true;
    }
    safe_mutex_handle(&dongle->dongle_mtx, UNLOCK);
    return (released);
}
