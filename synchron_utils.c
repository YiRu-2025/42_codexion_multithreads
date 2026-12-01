/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   synchron_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 16:08:04 by yru               #+#    #+#             */
/*   Updated: 2026/12/01 16:56:03 by yru              ###   ########.fr       */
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