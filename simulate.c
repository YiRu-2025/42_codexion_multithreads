/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simulate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yru <yru@student.42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/30 15:36:31 by yru               #+#    #+#             */
/*   Updated: 2026/12/03 18:59:59 by yru              ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

/*
same algo but ..
1) fake to lock the dongle
2) sleep until te monitor will bust it
*/
void	*single_coder(void *arg)
{
	t_coder *coder;

	coder = (t_coder *)arg;
	wait_all_threads(coder->table);
	set_long(&coder->coder_mtx, &coder->last_compile_time, gettime(MILISEC));
	increase_long(&coder->table->log_mutex, &coder->table->threads_running_nbr);
	write_status(TAKE_LEFT_DONGLE, coder, DEBUG_MODE);
	while (!simulation_finished(coder->table))
		usleep(200);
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
	write_status(TAKE_LEFT_DONGLE, coder, DEBUG_MODE);
	safe_mutex_handle(&coder->right_dongle->dongle_mtx, LOCK);
	write_status(TAKE_RIGHT_DONGLE, coder, DEBUG_MODE);
	
	// 2)
	set_long(&coder->coder_mtx, &coder->last_compile_time, gettime(MILISEC));
	coder->compile_cnt++;
	write_status(COMPILING, coder, DEBUG_MODE);
	precise_usleep(coder->table->time_to_compile, coder->table);
	if (coder->table->nbr_compile_required > 0
		&& coder->table->nbr_compile_required == coder->compile_cnt)
		set_bool(&coder->coder_mtx, &coder->full, true);
	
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
	//spinlock
	wait_all_threads(coder->table);
	
	// set time last compile
	set_long(&coder->coder_mtx, &coder->last_compile_time, gettime(MILISEC));
	// synchro with monitor
	// increase a table variable counter, with all threads running
	increase_long(&coder->table->log_mutex, &coder->table->threads_running_nbr);
	// set last compile time
	while (!simulation_finished(coder->table))
	{
		// am i full?
		if (coder->full) // todo: thread safe?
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
void	simulation_start(t_table *table)
{
	int	i;

	i = 0;
	if (table->nbr_compile_required == 0)
		return ; // back to main, clean
	else if (table->coder_nbr == 1)
		safe_thread_handle(&table->coders[0].thread_id, single_coder, &table->coders[0], CREATE);
	else
	{
		while (i++ < table->coder_nbr)
			safe_thread_handle(&table->coders[i].thread_id, simulation, &table->coders[i], CREATE);
	}
	// monitor
	safe_thread_handle(&table->monitor_thread, monitor_func, table, CREATE); //todo
	
	// start of simulation		
	table->start_simulation = gettime(MILISEC);
	
	// now all threads are ready
	set_bool(&table->log_mutex, &table->all_threads_ready, true);
	
	// wait for everyone
	i = 0;
	while (i++ < table->coder_nbr)
		safe_thread_handle(&table->coders[i].thread_id, NULL, NULL, JOIN);
	
	// if we manage to this line, all coders finished required compile
	set_bool(&table->log_mutex, &table->end_simulation, true);
	safe_thread_handle(&table->monitor_thread, NULL, NULL, JOIN);
}