/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   write.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 17:12:37 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 15:30:30 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void    print_status(
    t_coder_status status,
    t_coder *coder,
    long elapsed,
    bool debug)
{
    if (debug)
    {
        if (status == TAKE_LEFT_DONGLE && !simulation_finished(coder->table))
            printf("%-6ld""%d has taken the left dongle: %d\n", elapsed, coder->id, coder->left_dongle->dongle_id);
        else if (status == TAKE_RIGHT_DONGLE && !simulation_finished(coder->table))
            printf("%-6ld""%d has taken the right dongle: %d\n", elapsed, coder->id, coder->right_dongle->dongle_id);
        else if (status == COMPILING && !simulation_finished(coder->table))
        {
            safe_mutex_handle(&coder->coder_mtx, LOCK);
            printf("%-6ld""%d is compiling. finished %d times\n", elapsed, coder->id, coder->compile_cnt);
            safe_mutex_handle(&coder->coder_mtx, UNLOCK);
        }
        else if (status == DEBUGGING && !simulation_finished(coder->table))
            printf("%-6ld""%d is debugging\n", elapsed, coder->id);
        else if (status == REFACTORING && !simulation_finished(coder->table))
            printf("%-6ld""%d is refactoring\n", elapsed, coder->id);
        else if (status == BURNOUT && !simulation_finished(coder->table))
            printf("%-6ld""%d burned out\n", elapsed, coder->id);
    }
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
}

void    write_status(t_coder_status status, t_coder *coder, bool debug)
{
    t_table *table;
    long    elapsed;
    bool    should_print;

    table = coder->table;
    should_print = false;
    elapsed = gettime(MILISEC) - table->start_simulation;

    safe_mutex_handle(&table->state_mutex, LOCK);

    if (status == BURNOUT)
    {
        if (!table->end_simulation)
        {
            table->end_simulation = true;
            should_print = true;
        }
    }
    else if (!table->end_simulation)
        should_print = true;

    if (should_print)
    {
        safe_mutex_handle(&table->log_mutex, LOCK);
        print_status(status, coder, elapsed, debug);
        safe_mutex_handle(&table->log_mutex, UNLOCK);
    }

    if (status == BURNOUT)
        pthread_cond_broadcast(&table->state_cond);

    safe_mutex_handle(&table->state_mutex, UNLOCK);
}
