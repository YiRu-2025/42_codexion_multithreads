/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:36:31 by yru               #+#    #+#             */
/*   Updated: 2026/12/04 16:47:03 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
same algo but ..
1) fake to lock the dongle
2) sleep until te monitor will bust it
*/
void    *single_coder(void *arg)
{
    t_coder *coder;
    t_table *table;

    coder = (t_coder *)arg;
    table = coder->table;

    set_long(&coder->coder_mtx,
        &coder->last_compile_time, gettime(MILISEC));

    wait_all_threads(table);

    safe_mutex_handle(&coder->left_dongle->dongle_mtx, LOCK);

    write_status(TAKE_LEFT_DONGLE, coder, DEBUG_MODE);

    safe_mutex_handle(&table->state_mutex, LOCK);
    while (!table->end_simulation)
        pthread_cond_wait(&table->state_cond, &table->state_mutex);
    safe_mutex_handle(&table->state_mutex, UNLOCK);

    safe_mutex_handle(&coder->left_dongle->dongle_mtx, UNLOCK);

    return (NULL);
}

/*
compiling routine
1. take dongles
2. compile: write compile, update last compile, update compile count
	eventually bool full
3. release the dongles
*/
static void	compiling(t_coder *coder)
{
	// 1)
	safe_mutex_handle(&coder->left_dongle->dongle_mtx, LOCK);

	if (simulation_finished(coder->table))
	{
		safe_mutex_handle(&coder->left_dongle->dongle_mtx, UNLOCK);
		return ;
	}
	write_status(TAKE_LEFT_DONGLE, coder, DEBUG_MODE);

	safe_mutex_handle(&coder->right_dongle->dongle_mtx, LOCK);
	if (simulation_finished(coder->table))
	{
		safe_mutex_handle(&coder->right_dongle->dongle_mtx, UNLOCK);
		return ;
	}
	write_status(TAKE_RIGHT_DONGLE, coder, DEBUG_MODE);
	
	// 2)
	set_long(&coder->coder_mtx, &coder->last_compile_time, gettime(MILISEC));
	
	write_status(COMPILING, coder, DEBUG_MODE);
	precise_usleep(coder->table->time_to_compile, coder->table);
	if (coder->table->nbr_compile_required > 0
		&& coder->table->nbr_compile_required == coder->compile_cnt)
		set_bool(&coder->coder_mtx, &coder->full, true);
	
	safe_mutex_handle(&coder->coder_mtx, LOCK);
	coder->compile_cnt++;
	if (coder->table->nbr_compile_required > 0
		&& coder->compile_cnt >= coder->table->nbr_compile_required)
		coder->full = true;
	safe_mutex_handle(&coder->coder_mtx, UNLOCK);
	
	// 3)
	safe_mutex_handle(&coder->left_dongle->dongle_mtx, UNLOCK);
	safe_mutex_handle(&coder->right_dongle->dongle_mtx, UNLOCK);
}

/*
wait all coders, synchronize the start*/

void	*simulation(void *data)
{
	t_coder	*coder;

	coder = (t_coder *)data;
	set_long(&coder->coder_mtx,
    	&coder->last_compile_time,
    	gettime(MILISEC));

	wait_all_threads(coder->table);
	// set last compile time
	while (!simulation_finished(coder->table))
	{
		// am i full?
		if (get_bool(&coder->coder_mtx, &coder->full))
    		break;
			
		// compile
		compiling(coder);
		
		// debug -> write_status & precise usleep
		write_status(DEBUGGING, coder, DEBUG_MODE);
		precise_usleep(coder->table->time_to_debug, coder->table);
		
		// refactor
		write_status(REFACTORING, coder, DEBUG_MODE);
		precise_usleep(coder->table->time_to_refactor, coder->table);
	}
	return (NULL);
}

/*
actual simulation

- if no compiles required, return 
	- if only one coder -> ad hoc function
- create all threads, all coders
- create a monitor thread -> death or finish
- synchronize the begining of the simulation
		- pthread_create -> coder start running
		- every coder start simutaneously
- join everyone
*/
void    simulation_start(t_table *table)
{
    int i;

    if (table->nbr_compile_required == 0)
        return ;

    table->start_simulation = gettime(MILISEC);

    safe_thread_handle(
        &table->monitor_thread, monitor_func, table, CREATE);

    i = 0;
    while (i < table->coder_nbr)
    {
        if (table->coder_nbr == 1)
        {
            safe_thread_handle(
                &table->coders[i].thread_id,
                single_coder,
                &table->coders[i],
                CREATE);
        }
        else
        {
            safe_thread_handle(
                &table->coders[i].thread_id,
                simulation,
                &table->coders[i],
                CREATE);
        }
        i++;
    }

    /*
     * Release all coder threads at approximately the same time.
     */
    safe_mutex_handle(&table->state_mutex, LOCK);

    table->all_threads_ready = true;
    pthread_cond_broadcast(&table->start_cond);

    safe_mutex_handle(&table->state_mutex, UNLOCK);

    i = 0;
    while (i < table->coder_nbr)
    {
        safe_thread_handle(&table->coders[i].thread_id, NULL, NULL,JOIN);
        i++;
    }

    /*
     * All coders have finished their required compiles.
     * Wake up the monitor if it is waiting.
     */
    safe_mutex_handle(&table->state_mutex, LOCK);

    table->end_simulation = true;
    pthread_cond_broadcast(&table->state_cond);

    safe_mutex_handle(&table->state_mutex, UNLOCK);

    safe_thread_handle(
        &table->monitor_thread, NULL, NULL, JOIN);
}
