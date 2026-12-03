/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   getter_setter.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:52:39 by yru               #+#    #+#             */
/*   Updated: 2026/12/01 18:12:18 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
module containing setters_getters
avoid lock and unlock everywhere
*/
// bool
void    set_bool(t_mtx *mtx, bool *dest, bool val)
{
    safe_mutex_handle(mtx, LOCK);
    *dest = val;
    safe_mutex_handle(mtx, UNLOCK);
}

bool    get_bool(t_mtx *mtx, bool *val)
{
    bool    ret;
    
    safe_mutex_handle(mtx, LOCK);
    // reading thread safe
    ret = *val;
    safe_mutex_handle(mtx, UNLOCK);
    return (ret);
}

// long
void    set_long(t_mtx *mtx, long *dest, long val)
{
    safe_mutex_handle(mtx, LOCK);
    *dest = val;
    safe_mutex_handle(mtx, UNLOCK);
}

long    get_long(t_mtx *mtx, long *val)
{
    long    ret;
    
    safe_mutex_handle(mtx, LOCK);
    // reading thread safe
    ret = *val;
    safe_mutex_handle(mtx, UNLOCK);
    return (ret);
}

bool    simulation_finished(t_table *table)
{
    return (get_bool(&table->state_mutex, &table->end_simulation));
}