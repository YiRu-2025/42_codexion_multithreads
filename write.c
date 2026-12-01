/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:12:37 by yru               #+#    #+#             */
/*   Updated: 2026/12/01 17:40:39 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void    write_status_debug(t_coder_status status, t_coder *coder, long elapsed)
{
    
    if (status == TAKE_LEFT_DONGLE && !simulation_finished(coder->table))
        printf("%-6ld""%d has taken the left dongle: %d\n", elapsed, coder->id, coder->left_dongle->dongle_id);
    else if (status == TAKE_RIGHT_DONGLE && !simulation_finished(coder->table))
        printf("%-6ld""%d has taken the right dongle: %d\n", elapsed, coder->id, coder->right_dongle->dongle_id);
    else if (status == COMPILING && !simulation_finished(coder->table))
        printf("%-6ld""%d is compiling. finished %d times\n", elapsed, coder->id, coder->compile_cnt);
    else if (status == DEBUGGING && !simulation_finished(coder->table))
        printf("%-6ld""%d is debugging\n", elapsed, coder->id);
    else if (status == REFACTORING && !simulation_finished(coder->table))
        printf("%-6ld""%d is refactoring\n", elapsed, coder->id);
    
    else if (status == BURNOUT && !simulation_finished(coder->table))
        printf("%-6ld""%d burned out\n", elapsed, coder->id);
}

/*
* [time_ms] [coder_id] [action]
* BE CAREFUL: thread safe
*/

void    write_status(t_coder_status status, t_coder *coder, bool debug)
{
    long    elapsed;

    elapsed = gettime(MILISEC) - coder->table->start_simulation;
    if (coder->full)
        return ;
        
    safe_mutex_handle(&coder->table->state_mutex, LOCK);
    if (debug)
        write_status_debug(status, coder, elapsed);
    else
    {
        if ((status == TAKE_LEFT_DONGLE || status == TAKE_RIGHT_DONGLE) 
            && !simulation_finished(coder->table))
            printf("%-6ld""%d has taken a dongle\n", elapsed, coder->id);
        else if (status == COMPILING && !simulation_finished(coder->table))
            printf("%-6ld""%d is compiling\n", elapsed, coder->id);
        else if (status == DEBUGGING && !simulation_finished(coder->table))
            printf("%-6ld""%d is debugging\n", elapsed, coder->id);
        else if (status == REFACTORING && !simulation_finished(coder->table))
            printf("%-6ld""%d is refactoring\n", elapsed, coder->id);
        
        else if (status == BURNOUT && !simulation_finished(coder->table))
            printf("%-6ld""%d burned out\n", elapsed, coder->id);
    }

    safe_mutex_handle(&coder->table->state_mutex, UNLOCK);
}